#include "new/msu1.h"

#include "new/file.h"

enum
{
	MSU1_BUF_SIZE   = 32 * 1024,
	MSU1_PCM_HEADER = 8,
	MSU1_PHASE_STEP = (uint32_t) (((uint64_t) 44100 << 16) / 32040)
};

typedef struct
{
	FILE*    file;
	uint8_t* buf;
	uint32_t bufStart;
	uint32_t bufLen;
	uint32_t fileSize;
} MSU1Stream;

SMSU1 MSU1;

static MSU1Stream dataStream;
static MSU1Stream audioStream;
static int16_t    prevSampleL = 0;
static int16_t    prevSampleR = 0;
static int16_t    currSampleL = 0;
static int16_t    currSampleR = 0;

static void StreamClose(MSU1Stream* s)
{
	if (s->file)
	{
		fclose(s->file);
		s->file = NULL;
	}

	s->bufStart = 0;
	s->bufLen   = 0;
	s->fileSize = 0;
}

static bool StreamOpen(MSU1Stream* s, const char* suffix)
{
	StreamClose(s);

	if (!s->buf)
	{
		s->buf = malloc(MSU1_BUF_SIZE);

		if (!s->buf)
			return false;
	}

	s->file = OpenROMRelatedFile(suffix);

	if (!s->file)
		return false;

	fseek(s->file, 0, SEEK_END);
	long sz = ftell(s->file);
	fseek(s->file, 0, SEEK_SET);

	if (sz < 0)
	{
		StreamClose(s);
		return false;
	}

	s->fileSize = (uint32_t) sz;
	return true;
}

static noinline bool StreamRefill(MSU1Stream* s, uint32_t offset)
{
	if (!s->file || offset >= s->fileSize)
		return false;

	if (offset >= s->bufStart && offset < s->bufStart + s->bufLen)
		return true;

	uint32_t aligned = offset & ~(uint32_t) (MSU1_BUF_SIZE - 1);

	if (fseek(s->file, (long) aligned, SEEK_SET) != 0)
		return false;

	size_t n = fread(s->buf, 1, MSU1_BUF_SIZE, s->file);

	if (n == 0)
		return false;

	s->bufStart = aligned;
	s->bufLen   = (uint32_t) n;
	return offset < s->bufStart + s->bufLen;
}

static inline uint8_t StreamReadU8(MSU1Stream* s, uint32_t offset)
{
	if (!StreamRefill(s, offset))
		return 0;

	return s->buf[offset - s->bufStart];
}

static inline bool FetchNextStereoSample(int16_t* outL, int16_t* outR)
{
	if (!audioStream.file)
		return false;

	if (MSU1.audioPos + 4 > audioStream.fileSize)
	{
		if (MSU1.status & MSU1_FLAG_REPEATING)
			MSU1.audioPos = MSU1.loopPos;
		else
		{
			MSU1.status &= ~(MSU1_FLAG_PLAYING | MSU1_FLAG_REPEATING);
			return false;
		}
	}

	if (!StreamRefill(&audioStream, MSU1.audioPos) || MSU1.audioPos + 4 > audioStream.bufStart + audioStream.bufLen)
	{
		MSU1.status &= ~(MSU1_FLAG_PLAYING | MSU1_FLAG_REPEATING);
		return false;
	}

	const uint8_t* p = audioStream.buf + (MSU1.audioPos - audioStream.bufStart);
	*outL = (int16_t) Read16u(p);
	*outR = (int16_t) Read16u(p + 2);
	MSU1.audioPos += 4;
	return true;
}

bool MSU1OpenTrack(uint16_t track, uint32_t startSample)
{
	char suffix[24];
	snprintf(suffix, sizeof(suffix), "-%u.pcm", (unsigned) track);

	if (!StreamOpen(&audioStream, suffix) || audioStream.fileSize < MSU1_PCM_HEADER)
	{
		StreamClose(&audioStream);
		return false;
	}

	if (!StreamRefill(&audioStream, 0) || audioStream.bufLen < MSU1_PCM_HEADER)
	{
		StreamClose(&audioStream);
		return false;
	}

	if (memcmp(audioStream.buf, "MSU1", 4) != 0)
	{
		StreamClose(&audioStream);
		return false;
	}

	uint32_t loopSample = Read32u(audioStream.buf + 4);
	uint32_t totalSamples = (audioStream.fileSize - MSU1_PCM_HEADER) >> 2;

	if (totalSamples == 0)
	{
		StreamClose(&audioStream);
		return false;
	}

	if (loopSample >= totalSamples)
		loopSample = 0;

	if (startSample >= totalSamples)
		startSample = 0;

	MSU1.loopPos    = MSU1_PCM_HEADER + (loopSample << 2);
	MSU1.audioPos   = MSU1_PCM_HEADER + (startSample << 2);
	MSU1.audioPhase = 0;
	prevSampleL = prevSampleR = 0;
	currSampleL = currSampleR = 0;
	FetchNextStereoSample(&prevSampleL, &prevSampleR);
	FetchNextStereoSample(&currSampleL, &currSampleR);
	return true;
}

bool MSU1Init(void)
{
	memset(&MSU1, 0, sizeof(MSU1));

	if (!StreamOpen(&dataStream, ".msu"))
	{
		MSU1Deinit();
		return false;
	}

	MSU1Reset();
	return true;
}

void MSU1Deinit(void)
{
	StreamClose(&audioStream);
	StreamClose(&dataStream);

	free(audioStream.buf);
	free(dataStream.buf);
	audioStream.buf = NULL;
	dataStream.buf  = NULL;
	memset(&MSU1, 0, sizeof(MSU1));
}

void MSU1Reset(void)
{
	StreamClose(&audioStream);
	memset(&MSU1, 0, sizeof(MSU1));
	MSU1.status       = MSU1_REVISION;
	MSU1.currentTrack = 0xffff;
	MSU1.resumeTrack  = 0xffffffffu;
	prevSampleL = prevSampleR = 0;
	currSampleL = currSampleR = 0;
}

uint8_t MSU1GetByte(uint16_t addr)
{
	switch (addr)
	{
		case 0x2000:
			return MSU1.status;
		case 0x2001:
		{
			if (unlikely(MSU1.status & MSU1_FLAG_DATA_BUSY))
				return 0;

			uint32_t rel = MSU1.dataPos - dataStream.bufStart;

			if (likely(rel < dataStream.bufLen))
			{
				MSU1.dataPos++;
				return dataStream.buf[rel];
			}

			uint8_t val = StreamReadU8(&dataStream, MSU1.dataPos);
			MSU1.dataPos++;
			return val;
		}
		case 0x2002: return 'S';
		case 0x2003: return '-';
		case 0x2004: return 'M';
		case 0x2005: return 'S';
		case 0x2006: return 'U';
		case 0x2007: return '1';
		default:     return 0;
	}
}

void MSU1SetByte(uint8_t byte, uint16_t addr)
{
	switch (addr)
	{
		case 0x2000:
			MSU1.dataSeek = (MSU1.dataSeek & 0xffffff00u) | ((uint32_t) byte << 0);
			break;
		case 0x2001:
			MSU1.dataSeek = (MSU1.dataSeek & 0xffff00ffu) | ((uint32_t) byte << 8);
			break;
		case 0x2002:
			MSU1.dataSeek = (MSU1.dataSeek & 0xff00ffffu) | ((uint32_t) byte << 16);
			break;
		case 0x2003:
			MSU1.dataSeek = (MSU1.dataSeek & 0x00ffffffu) | ((uint32_t) byte << 24);
			MSU1.dataPos  = MSU1.dataSeek;
			MSU1.status  &= ~MSU1_FLAG_DATA_BUSY;
			StreamRefill(&dataStream, MSU1.dataPos);
			break;
		case 0x2004:
			MSU1.trackSeek = (MSU1.trackSeek & 0xff00u) | (uint16_t) byte;
			break;
		case 0x2005:
		{
			MSU1.trackSeek = (MSU1.trackSeek & 0x00ffu) | ((uint16_t) byte << 8);
			MSU1.status &= ~(MSU1_FLAG_PLAYING | MSU1_FLAG_REPEATING | MSU1_FLAG_AUDIO_BUSY | MSU1_FLAG_AUDIO_ERR);

			uint32_t startSample = 0;

			if (MSU1.trackSeek == MSU1.resumeTrack)
			{
				startSample      = MSU1.resumePos;
				MSU1.resumeTrack = 0xffffffffu;
				MSU1.resumePos   = 0;
			}

			MSU1.currentTrack = MSU1.trackSeek;

			if (!MSU1OpenTrack(MSU1.currentTrack, startSample))
			{
				MSU1.status |= MSU1_FLAG_AUDIO_ERR;
				MSU1.currentTrack = 0xffff;
			}

			break;
		}
		case 0x2006:
			MSU1.volume = byte;
			break;
		case 0x2007:
			if (MSU1.status & (MSU1_FLAG_AUDIO_BUSY | MSU1_FLAG_AUDIO_ERR))
				break;

			MSU1.control = byte;

			if (byte & MSU1_CMD_PLAY)
			{
				MSU1.status |= MSU1_FLAG_PLAYING;

				if (byte & MSU1_CMD_REPEAT)
					MSU1.status |= MSU1_FLAG_REPEATING;
				else
					MSU1.status &= ~MSU1_FLAG_REPEATING;
			}
			else
			{
				if ((byte & MSU1_CMD_RESUME) && (MSU1.status & MSU1_FLAG_PLAYING))
				{
					MSU1.resumeTrack = MSU1.currentTrack;
					MSU1.resumePos   = (MSU1.audioPos >= MSU1_PCM_HEADER) ? ((MSU1.audioPos - MSU1_PCM_HEADER) >> 2) : 0;
				}

				MSU1.status &= ~(MSU1_FLAG_PLAYING | MSU1_FLAG_REPEATING);
			}

			break;
		default:
			break;
	}
}

void MSU1MixSamples(int16_t* buffer, size_t sampleCount)
{
	if (!(MSU1.status & MSU1_FLAG_PLAYING) || MSU1.volume == 0 || !audioStream.file)
		return;

	const int32_t vol = MSU1.volume;
	size_t pairs = sampleCount >> 1;

	for (size_t i = 0; i < pairs; i++)
	{
		uint32_t frac = MSU1.audioPhase & 0xffffu;
		int32_t msuL = prevSampleL + (((currSampleL - prevSampleL) * (int32_t) frac) >> 16);
		int32_t msuR = prevSampleR + (((currSampleR - prevSampleR) * (int32_t) frac) >> 16);

		msuL = (msuL * vol) >> 8;
		msuR = (msuR * vol) >> 8;

		buffer[i * 2 + 0] = Clamp16s((int32_t) buffer[i * 2 + 0] + msuL);
		buffer[i * 2 + 1] = Clamp16s((int32_t) buffer[i * 2 + 1] + msuR);

		MSU1.audioPhase += MSU1_PHASE_STEP;

		while (MSU1.audioPhase >= 0x10000u)
		{
			MSU1.audioPhase -= 0x10000u;
			prevSampleL = currSampleL;
			prevSampleR = currSampleR;

			if (!FetchNextStereoSample(&currSampleL, &currSampleR))
				return;
		}
	}
}

void MSU1ReadDataBlock(uint8_t* dst, uint32_t len)
{
	if (unlikely(MSU1.status & MSU1_FLAG_DATA_BUSY) || !dataStream.file)
	{
		memset(dst, 0, len);
		return;
	}

	while (len > 0)
	{
		if (!StreamRefill(&dataStream, MSU1.dataPos))
		{
			memset(dst, 0, len);
			MSU1.dataPos += len;
			return;
		}

		uint32_t rel   = MSU1.dataPos - dataStream.bufStart;
		uint32_t avail = dataStream.bufLen - rel;
		uint32_t chunk = (len < avail) ? len : avail;

		memcpy(dst, dataStream.buf + rel, chunk);
		dst          += chunk;
		MSU1.dataPos += chunk;
		len          -= chunk;
	}
}

void MSU1SeekData(uint32_t offset)
{
	StreamRefill(&dataStream, offset);
}

#ifndef CHISNES_SNESAPU_H_
#define CHISNES_SNESAPU_H_

// DSP options ----------------------------------
#define DSP_ANALOG  0x01 // Simulate analog anomalies
#define DSP_OLDSMP  0x02 // Traditional ADPCM routine
#define DSP_SURND   0x04 //"Surround" sound
#define DSP_REVERSE 0x08 // Reverse stereo samples
#define DSP_NOECHO  0x10 // Disable echo (must not be bit 0 or 5, see disEcho)

// Mixing flags
#define MFLG_MUTE 0x01 // Mute voice
#define MFLG_KOFF 0x04 // Voice is in the process of keying off
#define MFLG_OFF  0x08 // Voice is currently inactive
#define MFLG_END  0x10 // End block was just played

// Envelope precision -------------------------
#define E_SHIFT 4 // Amount to shift envelope to get 4-bit signed value

typedef struct
{
	// Waveform --------
	uint16_t bCur; //-> current block
	uint8_t  bHdr; // Block Header for current block
	uint8_t  mFlg; // Mixing flags (see MixF)

	// Envelope --------
	uint8_t eMode; //[3-0] Current mode (see EnvM)
	//[6-4] ADSR mode to switch into from Gain
	//[7]   Envelope is idle
	uint8_t  eRIdx; // Index in RateTab (0-31)
	uint32_t eRate; // Rate of envelope adjustment (16.16)
	uint32_t eDec;  // Pitch DECIMAL (.16)
	int32_t  eVal;  // Current envelope value
	int32_t  eAdj;  // Amount to adjust envelope height
	int32_t  eDest; // Envelope Destination

	// Samples ---------
	int16_t sBuf[32]; // 32 + 32 bytes for decompressed sample blocks
	int8_t  sIdx;     //-> current sample in sBuf
	int32_t sP1;      // Last sample decompressed (prev1)
	int32_t sP2;      // Second to last sample (prev2)

	// Mixing ----------
	int32_t  mChnL;    // Channel Volume (-24.7)
	int32_t  mChnR;    // "  "
	uint32_t mOrgP;    // Original pitch rate converted from the DSP (16.16)
	uint32_t mOrgRate; // Pitch Rate before modulation (16.16)
	uint32_t mRate;    // Pitch Rate after modulation (16.16)
	uint32_t mDec;     // Pitch DECIMAL (.16) (used as delta for interpolation)
	int32_t  mOut;     // Last sample output before chn vol (used for pitch mod)
} VoiceMix;

extern VoiceMix mix[8]; // Mixing structures for each voice
extern int16_t    Loop[];
extern uint8_t    firCur;

bool8 InitAPUDSP();
void  DeinitAPUDSP();
void  ResetAPUDSP();
void  SetAPUDSPOpt(int chn, int bits, int32_t rate, int opts);
void  StoreAPUDSP();
void  RestoreAPUDSP();
void  RestoreSPCFile();
void  SetAPUDSPAmp(int32_t amp);
void  EmuAPUDSP(uint8_t* pBuf, int32_t num);
void  SetAPUDSP(uint8_t address, uint8_t data);
void  smpdsp_run();
void  ClearSamples();
void  SetBufferSize(int ms);
void  WriteSamples0(int32_t l, int32_t r);
void  WriteSamples(int32_t l, int32_t r);

#endif

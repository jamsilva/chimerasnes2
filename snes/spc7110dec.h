#ifndef CHISNES_SPC7110DEC_H_
#define CHISNES_SPC7110DEC_H_

typedef struct SPC7110Decomp
{
	public:
	uint8_t read();
	void  init(unsigned mode, unsigned offset, unsigned index);
	void  reset();

	SPC7110Decomp();
	~SPC7110Decomp();

	unsigned decomp_mode;
	unsigned decomp_offset;

	// read() will spool chunks half the size of decomp_buffer_size
	enum
	{
		decomp_buffer_size = SPC7110_DECOMP_BUFFER_SIZE
	}; // must be >= 64, and must be a power of two
	uint8_t*   decomp_buffer;
	unsigned decomp_buffer_rdoffset;
	unsigned decomp_buffer_wroffset;
	unsigned decomp_buffer_length;

	void  write(uint8_t data);
	uint8_t dataread();

	void mode0(bool8 init);
	void mode1(bool8 init);
	void mode2(bool8 init);

	static const uint8_t evolution_table[53][4];
	static const uint8_t mode2_context_table[32][2];

	struct
	{
		uint8_t index;
		uint8_t invert;
	} context[32];

	uint8_t probability(unsigned n);
	uint8_t next_lps(unsigned n);
	uint8_t next_mps(unsigned n);
	bool8  toggle_invert(unsigned n);

	unsigned morton16[2][256];
	unsigned morton32[4][256];
	unsigned morton_2x8(unsigned data);
	unsigned morton_4x8(unsigned data);
} SPC7110Decomp;

#endif

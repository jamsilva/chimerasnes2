#ifndef CHISNES_SETA_H_
#define CHISNES_SETA_H_

#define ST_010 0x01
#define ST_011 0x02
#define ST_018 0x03

typedef struct
{
	uint8_t input_params[16];
	uint8_t output_params[16];
	uint8_t op_reg;
	uint8_t execute;
	bool8 control_enable;
} SST010;

typedef struct
{
	bool8  waiting4command;
	uint8_t  status;
	uint8_t  command;
	uint32_t in_count;
	uint32_t in_index;
	uint32_t out_count;
	uint32_t out_index;
	uint8_t  parameters[512];
	uint8_t  output[512];
} SST011;

typedef struct
{
	bool8  waiting4command;
	uint8_t  status;
	uint8_t  part_command;
	uint8_t  pass;
	uint32_t command;
	uint32_t in_count;
	uint32_t in_index;
	uint32_t out_count;
	uint32_t out_index;
	uint8_t  parameters[512];
	uint8_t  output[512];
} SST018;

extern SST010 ST010;
extern SST011 ST011;
extern SST018 ST018;

uint8_t GetST010(uint32_t);
void  SetST010(uint32_t, uint8_t);
uint8_t GetST011(uint32_t);
void  SetST011(uint32_t, uint8_t);
uint8_t GetST018(uint32_t);
void  SetST018(uint8_t, uint32_t);
uint8_t GetSetaDSP(uint32_t);
void  SetSetaDSP(uint8_t, uint32_t);

extern uint8_t (*GetSETA)(uint32_t);
extern void (*SetSETA)(uint32_t, uint8_t);

#endif

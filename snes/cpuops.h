#ifndef CHISNES_CPUOPS_H_
#define CHISNES_CPUOPS_H_

void S9xOpcode_NMI(void);
void S9xOpcode_IRQ(void);

#define CHECK_FOR_IRQ()                                           \
	if (CPU.IRQActive && !CheckFlag(IRQ) && !Settings.DisableIRQ) \
	S9xOpcode_IRQ()

#endif

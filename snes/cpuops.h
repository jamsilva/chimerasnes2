#ifndef CHISNES_CPUOPS_H_
#define CHISNES_CPUOPS_H_

void Opcode_NMI();
void Opcode_IRQ();

#define CHECK_FOR_IRQ()                                           \
	if (CPU.IRQActive && !CheckIRQ() && !Settings.DisableIRQ) \
	Opcode_IRQ()

#endif

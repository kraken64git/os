#pragma once

#include <stdint.h>
#include <arch/x86_64/pic.h>

#define INT_HANDLERS 256

typedef struct {
    uintptr_t r15, r14, r13, r12;
	uintptr_t r11, r10, r9, r8;
	uintptr_t rbp, rdi, rsi, rdx, rcx, rbx, rax;
	uintptr_t intNo, errCode;
	uintptr_t rip, cs, rflags, rsp, ss;
} __attribute__((packed)) Registers;

typedef struct {
    uint16_t baseLow;
    uint16_t selector;
    uint8_t zero;
    uint8_t  flags;
    uint16_t baseMid;
    uint32_t baseHigh;
    uint32_t reserved;
} __attribute__((packed)) IdtEntry;

typedef struct {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) IdtPtr;

typedef Registers* (*intHandler)(Registers *);

extern Registers* isr0(Registers*);
extern Registers* isr1(Registers*);
extern Registers* isr2(Registers*);
extern Registers* isr3(Registers*);
extern Registers* isr4(Registers*);
extern Registers* isr5(Registers*);
extern Registers* isr6(Registers*);
extern Registers* isr7(Registers*);
extern Registers* isr8(Registers*);
extern Registers* isr9(Registers*);
extern Registers* isr10(Registers*);
extern Registers* isr11(Registers*);
extern Registers* isr12(Registers*);
extern Registers* isr13(Registers*);
extern Registers* isr14(Registers*);
extern Registers* isr15(Registers*);
extern Registers* isr16(Registers*);
extern Registers* isr17(Registers*);
extern Registers* isr18(Registers*);
extern Registers* isr19(Registers*);
extern Registers* isr20(Registers*);
extern Registers* isr21(Registers*);
extern Registers* isr22(Registers*);
extern Registers* isr23(Registers*);
extern Registers* isr24(Registers*);
extern Registers* isr25(Registers*);
extern Registers* isr26(Registers*);
extern Registers* isr27(Registers*);
extern Registers* isr28(Registers*);
extern Registers* isr29(Registers*);
extern Registers* isr30(Registers*);
extern Registers* isr31(Registers*);
extern Registers* irq0(Registers*);
extern Registers* irq1(Registers*);
extern Registers* irq2(Registers*);
extern Registers* irq3(Registers*);
extern Registers* irq4(Registers*);
extern Registers* irq5(Registers*);
extern Registers* irq6(Registers*);
extern Registers* irq7(Registers*);
extern Registers* irq8(Registers*);
extern Registers* irq9(Registers*);
extern Registers* irq10(Registers*);
extern Registers* irq11(Registers*);
extern Registers* irq12(Registers*);
extern Registers* irq13(Registers*);
extern Registers* irq14(Registers*);
extern Registers* irq15(Registers*);

#define IRQ_BASE            0x20
#define IRQ0_TIMER          0x00
#define IRQ1_KEYBOARD       0x01
#define IRQ2_CASCADE        0x02
#define IRQ3_SERIAL_PORT2   0x03
#define IRQ4_SERIAL_PORT1   0x04
#define IRQ5_RESERVED       0x05
#define IRQ6_DISKETTE_DRIVE 0x06
#define IRQ7_PARALLEL_PORT  0x07
#define IRQ8_CMOS_CLOCK     0x08
#define IRQ9_CGA            0x09
#define IRQ10_RESERVED      0x0A
#define IRQ11_RESERVED      0x0B
#define IRQ12_AUXILIARY     0x0C
#define IRQ13_FPU           0x0D
#define IRQ14_HARD_DISK     0x0E
#define IRQ15_RESERVED      0x0F

void isrHandler(Registers* regs);
void irqHandler(Registers* regs);
void isrRegisterHandler(int num, intHandler handler);
void idtSetEntry(uint8_t id, intHandler handler, uint16_t selector, uint8_t flags);
void InitIdt();

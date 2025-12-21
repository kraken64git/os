#include <arch/x86_64/idt.h>
#include <drivers/display.h>

static IdtEntry idt[256];
static IdtPtr idtPtr;

intHandler handlers[INT_HANDLERS];
const char *exceptionMsgs[32] = {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "BOUND Range Exceeded",
    "Invalid Opcode",
    "Device Not Available (No Math Coprocessor)",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection",
    "Page Fault",
    "Unknown Interrupt (intel reserved)",
    "x87 FPU Floating-Point Error (Math Fault)",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved"
};

static void memHandler(Registers* regs) {
	if (handlers[regs->intNo]) {
		intHandler handler = handlers[regs->intNo];
		handler(regs);
	}
}

void isrHandler(Registers* regs) {
	const char* msg = exceptionMsgs[regs->intNo];
	write(0, 30, 0xff0000, (char*) msg);

    asm volatile ("hlt");
	
	memHandler(regs);
}

void irqHandler(Registers* regs) {
	memHandler(regs);
	
    uint8_t irq = regs->intNo - 32;
	picSendEoi(irq);
}

void isrRegisterHandler(int num, intHandler handler) {
	if (num < INT_HANDLERS)
		handlers[num] = handler;
}

void idtSetEntry(uint8_t id, intHandler handler, uint16_t selector, uint8_t flags) {
    IdtEntry* this = &idt[id];
    uintptr_t base = (uintptr_t) handler;
    this->baseLow = base & 0xFFFF;
    this->baseMid = (base >> 16) & 0xFFFF;
    this->baseHigh = (base >> 32) & 0xFFFFFFFF;
    this->selector = selector;
    this->zero = 0;
    this->flags = flags;
    this->reserved = 0;
}

void InitIdt() {
    idtPtr.limit = sizeof(idt);
    idtPtr.base = (uintptr_t)&idt;
	InitPic();

    idtSetEntry(0,  isr0,  0x08, 0x8E);
	idtSetEntry(1,  isr1,  0x08, 0x8E);
	idtSetEntry(2,  isr2,  0x08, 0x8E);
	idtSetEntry(3,  isr3,  0x08, 0x8E);
	idtSetEntry(4,  isr4,  0x08, 0x8E);
	idtSetEntry(5,  isr5,  0x08, 0x8E);
	idtSetEntry(6,  isr6,  0x08, 0x8E);
	idtSetEntry(7,  isr7,  0x08, 0x8E);
	idtSetEntry(8,  isr8,  0x08, 0x8E);
	idtSetEntry(9,  isr9,  0x08, 0x8E);
	idtSetEntry(10, isr10, 0x08, 0x8E);
	idtSetEntry(11, isr11, 0x08, 0x8E);
	idtSetEntry(12, isr12, 0x08, 0x8E);
	idtSetEntry(13, isr13, 0x08, 0x8E);
	idtSetEntry(14, isr14, 0x08, 0x8E);
	idtSetEntry(15, isr15, 0x08, 0x8E);
	idtSetEntry(16, isr16, 0x08, 0x8E);
	idtSetEntry(17, isr17, 0x08, 0x8E);
	idtSetEntry(18, isr18, 0x08, 0x8E);
	idtSetEntry(19, isr19, 0x08, 0x8E);
	idtSetEntry(20, isr20, 0x08, 0x8E);
	idtSetEntry(21, isr21, 0x08, 0x8E);
	idtSetEntry(22, isr22, 0x08, 0x8E);
	idtSetEntry(23, isr23, 0x08, 0x8E);
	idtSetEntry(24, isr24, 0x08, 0x8E);
	idtSetEntry(25, isr25, 0x08, 0x8E);
	idtSetEntry(26, isr26, 0x08, 0x8E);
	idtSetEntry(27, isr27, 0x08, 0x8E);
	idtSetEntry(28, isr28, 0x08, 0x8E);
	idtSetEntry(29, isr29, 0x08, 0x8E);
	idtSetEntry(30, isr30, 0x08, 0x8E);
	idtSetEntry(31, isr31, 0x08, 0x8E);
	idtSetEntry(32, irq0,  0x08, 0x8E);
	idtSetEntry(33, irq1,  0x08, 0x8E);
	idtSetEntry(34, irq2,  0x08, 0x8E);
	idtSetEntry(35, irq3,  0x08, 0x8E);
	idtSetEntry(36, irq4,  0x08, 0x8E);
	idtSetEntry(37, irq5,  0x08, 0x8E);
	idtSetEntry(38, irq6,  0x08, 0x8E);
	idtSetEntry(39, irq7,  0x08, 0x8E);
	idtSetEntry(40, irq8,  0x08, 0x8E);
	idtSetEntry(41, irq9,  0x08, 0x8E);
	idtSetEntry(42, irq10, 0x08, 0x8E);
	idtSetEntry(43, irq11, 0x08, 0x8E);
	idtSetEntry(44, irq12, 0x08, 0x8E);
	idtSetEntry(45, irq13, 0x08, 0x8E);
	idtSetEntry(46, irq14, 0x08, 0x8E);
	idtSetEntry(47, irq15, 0x08, 0x8E);

    asm volatile ("lidt %0" : : "m"(idtPtr));
	asm volatile ("sti");
}

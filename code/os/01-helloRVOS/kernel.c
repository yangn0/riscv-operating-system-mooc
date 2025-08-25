extern void uart_init(void);
extern void uart_puts(char *s);
extern int printf(const char *s, ...);

extern void trap_init(void);

void smode_code(void);

void umode_code(void);

void start_kernel(void)
{
	unsigned int x, a;
	trap_init();
	uart_init();
	uart_puts("Hello, M-mode!\n");

	// set PMP
	x = 0x10000FFF >> 2; // address of UART
	asm volatile("csrw pmpaddr0, %0" : : "r" (x));
	x = 0x8000FFFF >> 2; // address of code
	asm volatile("csrw pmpaddr1, %0" : : "r" (x));
	x= 0x1F << 8 | 0x1F;; // set A=3 X=1 W=1 R=1 for both entry0&entry1
	asm volatile("csrw pmpcfg0, %0" : : "r" (x));

	/* 设置mstatus，使mret返回到S-mode,且进入smode_code运行 */
	x = 1 << 11 | 1 << 7;
	asm volatile("csrrs x0, mstatus, %0" : : "r"(x));
	x = (unsigned int)smode_code;
	asm volatile("csrrs x0, mepc, %0" : : "r"(x));
	asm volatile("mret");

	/* M-mode PMP test */
	// a = *(volatile int *)0x90000000; // M-mode下读取0x90000000内容
	// printf("Read: %lx\n", a); // M-mode下访问UART设备

	// x = 0x90000FFF >> 2;
	// asm volatile("csrw pmpaddr63, %0" : : "r" (x));

	// x= 0x9E << 24; // set L=1 A=3 X=1 W=1 R=0 for entry0
	// asm volatile("csrw pmpcfg15, %0" : : "r" (x));

	// a = *(volatile int *)0x90000000; // M-mode下读取0x90000000内容
	// printf("Read: %lx\n", a); // M-mode下访问UART设备

	while (1)
	{
	}; // stop here!
}

void smode_code(void)
{
	unsigned int x, addr;
	uart_puts("Hello, S-mode!\n");
	addr = *(unsigned int *)0x80000000; // S-mode下读取0x80000000内容
	printf("Read: %lx\n", addr);		// S-mode下访问UART设备

	/* set SPMP */
	x = 0xffffffff; // 0x0-0xffffffff区域让u-mode和S-mode访问
	x = x >> 2;
	asm volatile("csrw 0x510, %0" : : "r"(x));
	x = 0x0F;
	asm volatile("csrw 0x500, %0" : : "r"(x));
	x = 0xffffffff;
	asm volatile("csrw 0x550, %0" : : "r"(x)); // spmpswitch

	/* 设置sstatus，使sret返回到U-mode,且进入umode_code运行 */
	x = 0 << 8 | 1 << 5; // set SPP=0, SPIE=1
	asm volatile("csrrs x0, sstatus, %0" : : "r"(x));
	x = (unsigned int)umode_code;
	asm volatile("csrrs x0, sepc, %0" : : "r"(x));
	asm volatile("sret");

	while (1)
	{
	}
}

void umode_code(void)
{
	int a;
	uart_puts("Hello, U-mode!\n");
	a = *(int *)0x80000000;	  // U-mode下读取0x80000000内容
	printf("Read: %lx\n", a); // U-mode下访问UART设备
	while (1)
	{
	}
}
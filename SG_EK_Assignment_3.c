/*
===============================================================================
 Name        : Assignment_3.c
 Author      : $(Spencer Garton and Elliot Kim)
 Description : This is our code for Assignment 3.
===============================================================================
*/

#define CLKSRCSEL (*(volatile unsigned int *)0x400FC10C)
#define PLL0CON (*(volatile unsigned int *)0x400FC080)
#define PLL0CFG (*(volatile unsigned int *)0x400FC084)
#define CCLKCFG (*(volatile unsigned int *)0x400FC104)
#define PLL0FEED (*(volatile unsigned int *)0x400FC08C)
#define PLL0STAT (*(volatile unsigned int *)0x400FC088)
#define PINSEL3 (*(volatile unsigned int *)0x4002C00C)
#define CLKOUTCFG (*(volatile unsigned int *)0x400FC1C8)

int main(void)
{

	CLKOUTCFG = 0;
	CLKOUTCFG |= (1<<8);
	PINSEL3 &= ~(1<<23);
	PINSEL3 |= (1<<22);

	// 1. Disconnect PLL0 with one feed sequence if PLL0 is already connected

	PLL0CON &= ~(1<<1);

	// feed sequence
	PLL0FEED = 0xAA;
	PLL0FEED = 0x55;

	// 2. Disable PLL0 with one feed sequence

	PLL0CON &= ~(1<<0);

	PLL0FEED = 0xAA;
	PLL0FEED = 0x55;

	// 3. change the CPU Clock Divider setting to speed up operation without PLL0
	// 	( set it to 0 )

	CCLKCFG = 0;

	// 4. Write the Clock Source Selection Control register to change the clock source if needed

	CLKSRCSEL = 0; // using irc_osc

	// 5. Write to the PLL0CFG and make it effective with one feed sequence.
	//	The PLL0CFG can only be updated when PLL0 is disabled.

	// value of M is 66 (from 67-1)
	// value of N is 0  (from 1-1)
	//	0x42 is hex for 66
	PLL0CFG = 0x42;

	PLL0FEED = 0xAA;
	PLL0FEED = 0x55;

	// 6. Enable PLL0 with one feed sequence.

	PLL0CON |= (1<<0);

	PLL0FEED = 0xAA;
	PLL0FEED = 0x55;

	// 7. Wait for PLL0 to achieve lock by monitoring the PLOCK0 bit in the PLL0STAT register, or
	//	using the PLOCK0 interrupt, or wait for a fixed time when the input clock to PLL0 is slow.

	// waits until the frequency is locked on
	while(((PLL0STAT >> 26) & 1) == 0) {
		;	// does nothing (essentially a wait function)
	}

	// 8. Change the CPU Clock Divider setting for the operation with PLL0.

	CCLKCFG = 119;

	// 9. Connect PLL0 with one feed sequence

	PLL0CON |= (1<<1);

	PLL0FEED = 0xAA;
	PLL0FEED = 0x55;

	return 0;

}

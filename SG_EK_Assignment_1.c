/*
===============================================================================
 Name        : SG_EK_Assignment_1.c
 Author      : $(Spencer Garton and Elliot Kim)
 Description : This is our code for Assignment 1.
===============================================================================
*/

#define FIO0DIR (*(volatile unsigned int *)0x2009c000)
#define FIO0PIN (*(volatile unsigned int *)0x2009c014)

// Waste time by counting from 0 to ticks
void wait_ticks(int ticks)
{
	volatile int count;
	for (count=0; count<ticks; count++) {
		// do nothing
	}
}

int main(void) {
	FIO0DIR |= (1<<22); // configure port 0 bit 22 as output
	while(1) {
		FIO0PIN |= (1<<22); // make port 0 bit 22 go high
		wait_ticks(29518);
		FIO0PIN &= ~(1<<22); // make port 0 bit 22 go low
		wait_ticks(44276);
	}
	return 0 ;
}

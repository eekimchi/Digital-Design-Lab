/*
===============================================================================
 Name        : SG_EK_Assignment_2.c
 Author      : $(Spencer Garton and Elliot Kim)
 Description : This is our code for Assignment 2.
===============================================================================
*/

#define FIO0DIR (*(volatile unsigned int *)0x2009c000)	// define register 0
#define FIO2DIR (*(volatile unsigned int *)0x2009c040)	// define register 2
#define FIO0PIN (*(volatile unsigned int *)0x2009c014)	// define pins in register 0
#define FIO2PIN (*(volatile unsigned int *)0x2009c054)	// define pins in register 2
#define PINMODE2 (*(volatile unsigned int *)0x4002c048) // define pins for switches in register 2

// create a wait function
void wait(float secs)
{
	volatile int count = secs*3.7e5;
	while (count>0)
		count--;
}

// clock cycle buffer
volatile int busywork;

// turn counter
int counter = 1;

// assign 9 bit numbers for
//  player 1 and player 2 and the total placed
int player1 = 0b000000000;
int player2 = 0b000000000;
int placedvalues = 0b000000000;

// initialize our ports
void initializePorts(void)
{
	FIO0DIR |= (1<<9);	// pin 5 YELLOW LED 1
	FIO0DIR |= (1<<8);	// pin 6 YELLOW LED 2
	FIO0DIR |= (1<<7);	// pin 7 YELLOW LED 3
	FIO0DIR |= (1<<6);	// pin 8 YELLOW LED 4
	FIO0DIR |= (1<<0);	// pin 9 YELLOW LED 5
	FIO0DIR |= (1<<1);	// pin 10 YELLOW LED 6
	FIO0DIR |= (1<<18);	// pin 11 YELLOW LED 7
	FIO0DIR |= (1<<17);	// pin 12 YELLOW LED 8
	FIO0DIR |= (1<<15);	// pin 13 YELLOW LED 9
	FIO0DIR |= (1<<16);	// pin 14 GREEN LED 1
	FIO0DIR |= (1<<23);	// pin 15 GREEN LED 2
	FIO0DIR |= (1<<24);	// pin 16 GREEN LED 3
	FIO0DIR |= (1<<25);	// pin 17 GREEN LED 4
	FIO0DIR |= (1<<26);	// pin 18 GREEN LED 5
	FIO0DIR |= (1<<2);	// pin 0_2 GREEN LED 6
	FIO0DIR |= (1<<3);	// pin 0_3 GREEN LED 7
	FIO0DIR |= (1<<21);	// pin 0_21 GREEN LED 8
	FIO0DIR |= (1<<22);	// pin 0_22 GREEN LED 9

	FIO2DIR &= ~(1<<0);	// pin 26 SWITCH 1 INPUT
	FIO2DIR &= ~(1<<1);	// pin 25 SWITCH 2 INPUT
	FIO2DIR &= ~(1<<2); // pin 24 SWITCH 3 INPUT
	FIO2DIR &= ~(1<<3); // pin 23 SWITCH 4 INPUT
	FIO2DIR &= ~(1<<4); // pin 22 SWITCH 5 INPUT
	FIO2DIR &= ~(1<<5); // pin 21 SWITCH 6 INPUT
	FIO2DIR &= ~(1<<6); // pin 2_6 SWITCH 7 INPUT
	FIO2DIR &= ~(1<<7); // pin 2_7 SWITCH 8 INPUT
	FIO2DIR &= ~(1<<8); // pin 2_8 SWITCH 9 INPUT

	PINMODE2 |= (1<<1) | (1<<0);	// SWITCH 1 PULL-DOWN
	PINMODE2 |= (1<<3) | (1<<2);	// SWITCH 2 PULL-DOWN
	PINMODE2 |= (1<<5) | (1<<4);	// SWITCH 3 PULL-DOWN
	PINMODE2 |= (1<<7) | (1<<6);	// SWITCH 4 PULL-DOWN
	PINMODE2 |= (1<<9) | (1<<8);	// SWITCH 5 PULL-DOWN
	PINMODE2 |= (1<<11) | (1<<10);	// SWITCH 6 PULL-DOWN
	PINMODE2 |= (1<<13) | (1<<12);	// SWITCH 7 PULL-DOWN
	PINMODE2 |= (1<<15) | (1<<14);	// SWITCH 8 PULL-DOWN
	PINMODE2 |= (1<<17) | (1<<16);	// SWITCH 9 PULL-DOWN

	busywork++;
}

// set all LEDs to be off
void reset(void)
{
	FIO0PIN &= ~(1<<9);
	busywork++;
	FIO0PIN &= ~(1<<8);
	busywork++;
	FIO0PIN &= ~(1<<7);
	busywork++;
	FIO0PIN &= ~(1<<6);
	busywork++;
	FIO0PIN &= ~(1<<0);
	busywork++;
	FIO0PIN &= ~(1<<1);
	busywork++;
	FIO0PIN &= ~(1<<18);
	busywork++;
	FIO0PIN &= ~(1<<17);
	busywork++;
	FIO0PIN &= ~(1<<15);
	busywork++;
	FIO0PIN &= ~(1<<16);
	busywork++;
	FIO0PIN &= ~(1<<23);
	busywork++;
	FIO0PIN &= ~(1<<24);
	busywork++;
	FIO0PIN &= ~(1<<25);
	busywork++;
	FIO0PIN &= ~(1<<26);
	busywork++;
	FIO0PIN &= ~(1<<2);
	busywork++;
	FIO0PIN &= ~(1<<3);
	busywork++;
	FIO0PIN &= ~(1<<21);	
	busywork++;
	FIO0PIN &= ~(1<<22);	
	busywork++;
}

// run an update function to check if a win condition has been met
void update(void)
{
	if (((player1 >> 8) & 1) == 1 && ((player1 >> 7) & 1) == 1 && ((player1 >> 6) & 1) == 1) {	// condition where p1 wins via first row
		// simple blink to indicate that somebody has won
		wait(1);
		FIO0PIN &= ~(1<<9) & ~(1<<8) & ~(1<<7);
		wait(1);
		FIO0PIN |= (1<<9) | (1<<8) | (1<<7);
		wait(1);
		counter = 10;	// set counter to 10 so that the game gets reset within our main function
	}
	else if (((player1 >> 5) & 1) == 1 && ((player1 >> 4) & 1) == 1 && ((player1 >> 3) & 1) == 1) {	// condition where p1 wins via second row
		wait(1);
		FIO0PIN &= ~(1<<6) & ~(1<<0) & ~(1<<1);
		wait(1);
		FIO0PIN |= (1<<6) | (1<<0) | (1<<1);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 2) & 1) == 1 && ((player1 >> 1) & 1 ) == 1 && ((player1 >> 0) & 1) == 1) {	// condition where p1 wins via third row
		wait(1);
		FIO0PIN &= ~(1<<18) & ~(1<<17) & ~(1<<15);
		wait(1);
		FIO0PIN |= (1<<18) | (1<<17) | (1<<15);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 8) & 1) == 1 && ((player1 >> 5) & 1) == 1 && ((player1 >> 2) & 1) == 1) {	// condition where p1 wins via first column
		wait(1);
		FIO0PIN &= ~(1<<9) & ~(1<<6) & ~(1<<18);
		wait(1);
		FIO0PIN |= (1<<9) | (1<<6) | (1<<18);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 7) & 1) == 1 && ((player1 >> 4) & 1) == 1 && ((player1 >> 1) & 1) == 1) {	// condition where p1 wins via second column
		wait(1);
		FIO0PIN &= ~(1<<8) & ~(1<<0) & ~(1<<17);
		wait(1);
		FIO0PIN |= (1<<8) | (1<<0) | (1<17);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 6) & 1) == 1 && ((player1 >> 3) & 1) == 1 && ((player1 >> 0) & 1) == 1) {	// condition where p1 wins via third column
		wait(1);
		FIO0PIN &= ~(1<<7) & ~(1<<1) & ~(1<<15);
		wait(1);
		FIO0PIN |= (1<<7) | (1<<1) | (1<<15);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 8) & 1) == 1 && ((player1 >> 4) & 1) == 1 && ((player1 >> 0) & 1) == 1) {	// condition where p1 wins via 1-5-9 diagonal
		wait(1);
		FIO0PIN &= ~(1<<9) & ~(1<<0) & ~(1<<15);
		wait(1);
		FIO0PIN |= (1<<9) | (1<<0) | (1<<15);
		wait(1);
		counter = 10;
	}
	else if (((player1 >> 6) & 1)== 1 && ((player1 >> 4) & 1) == 1 && ((player1 >> 2) & 1) == 1) {	// condition where p1 wins via 3-5-7 diagonal
		wait(1);
		FIO0PIN &= ~(1<<7) & ~(1<<0) & ~(1<<18);
		wait(1);
		FIO0PIN |= (1<<7) | (1<<0) | (1<<18);
		wait(1);
		counter = 10;
	}

	// exact same winning conditions but for player 2
	else if (((player2 >> 8) & 1) == 1 && ((player2 >> 7) & 1) == 1 && ((player2 >> 6) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<16) & ~(1<<23) & ~(1<<24);
		wait(1);
		FIO0PIN |= (1<<16) | (1<<23) | (1<<24);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 5) & 1) == 1 && ((player2 >> 4) & 1) == 1 && ((player2 >> 3) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<25) & ~(1<<26) & ~(1<<2);
		wait(1);
		FIO0PIN |= (1<<25) | (1<<26) | (1<<2);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 2) & 1) == 1 && ((player2 >> 1) & 1) == 1 && ((player2 >> 0) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<3) & ~(1<<21) & ~(1<<22);
		wait(1);
		FIO0PIN |= (1<<3) | (1<<21) | (1<<22);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 8) & 1) == 1 && ((player2 >> 5) & 1) == 1 && ((player2 >> 2) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<16) & ~(1<<25) & ~(1<<3);
		wait(1);
		FIO0PIN |= (1<<16) | (1<<25) | (1<<3);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 7) & 1) == 1 && ((player2 >> 4) & 1) == 1 && ((player2 >> 1) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<23) & ~(1<<26) & ~(1<<21);
		wait(1);
		FIO0PIN |= (1<<23) | (1<<26) | (1<<21);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 6) & 1) == 1 && ((player2 >> 3) & 1) == 1 && ((player2 >> 0) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<24) & ~(1<<2) & ~(1<<22);
		wait(1);
		FIO0PIN |= (1<<24) | (1<<2) | (1<<22);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 8) & 1) == 1 && ((player2 >> 4) & 1) == 1 && ((player2 >> 0) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<16) & ~(1<<26) & ~(1<<22);
		wait(1);
		FIO0PIN |= (1<<16) | (1<<26) | (1<<22);
		wait(1);
		counter = 10;
	}
	else if (((player2 >> 6) & 1) == 1 && ((player2 >> 4) & 1) == 1 && ((player2 >> 2) & 1) == 1) {
		wait(1);
		FIO0PIN &= ~(1<<24) & ~(1<<26) & ~(1<<3);
		wait(1);
		FIO0PIN |= (1<<24) | (1<<26) | (1<<3);
		wait(1);
		counter = 10;
	}
}

// set up our switches
int switch1(void)
{
		return (FIO2PIN >> 0) & 1;
		busywork++;
}	

int switch2(void)
{
		return (FIO2PIN >> 1) & 1;
		busywork++;
}	

int switch3(void)
{
		return (FIO2PIN >> 2) & 1;
		busywork++;
}	

int switch4(void)
{
		return (FIO2PIN >> 3) & 1;
		busywork++;
}	

int switch5(void)
{
		return (FIO2PIN >> 4) & 1;
		busywork++;
}	

int switch6(void)
{
		return (FIO2PIN >> 5) & 1;
		busywork++;
}	

int switch7(void)
{
		return (FIO2PIN >> 6) & 1;
		busywork++;
}	

int switch8(void)
{
		return (FIO2PIN >> 7) & 1;
		busywork++;
}	

int switch9(void)
{
		return (FIO2PIN >> 8) & 1;
		busywork++;
}	

// our main function
int main(void) {

	initializePorts();	// initialize our ports
	reset();	// start the game in a reseted state
	update();

	while(1) {

		// condition for when the game ends in a draw/start over
		if (counter == 10) {
			wait(3);
			reset();	// reset LEDs
			// reset internal counters
			placedvalues = 0b000000000;
			player1 = 0b000000000;
			player2 = 0b000000000;
			counter = 1;
		}

		// condition for space 1 (top left)
		if (switch1()) {
			if ((placedvalues >> 8) & 1) {	
				;	// prevent override and in case someone accidentally presses an occupied space
			}
			// if the space isn't occupied and it is player 1's turn	
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<9);	// set respective color LED on for player 1
				busywork++;
				placedvalues |= (1<<8);	// makes sure this spot can't be overridden
				player1 |= (1<<8);
				counter++;
				update();	// checks if a win condition has been met

			}
			// if the space isn't occupied and it is player 2's turn
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<16);	// set respective color LED on for player 2
				busywork++;
				placedvalues |= (1<<8);	// makes sure this spot can't be overridden
				player2 |= (1<<8);
				counter++;
				update();	// checks if a win condition has been met
			}
		}

		// condition for space 2 (top middle)
		if (switch2()) {
			if ((placedvalues >> 7) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<8);
				busywork++;
				placedvalues |= (1<<7);
				player1 |= (1<<7);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<23);
				busywork++;
				placedvalues |= (1<<7);
				player2 |= (1<<7);
				counter++;
				update();
			}
		}

		// condition for space 3 (top right)
		if (switch3()) {
			if ((placedvalues >> 6) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<7);
				busywork++;
				placedvalues |= (1<<6);
				player1 |= (1<<6);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<24);
				busywork++;
				placedvalues |= (1<<6);
				player2 |= (1<<6);
				counter++;
				update();
			}
		}

		// condition for space 4 (middle left)
		if (switch4()) {
			if ((placedvalues >> 5) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<6);
				busywork++;
				placedvalues |= (1<<5);
				player1 |= (1<<5);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<25);
				busywork++;
				placedvalues |= (1<<5);
				player2 |= (1<<5);
				counter++;
				update();
			}
		}

		// condition for space 5 (middle middle)
		if (switch5()) {
			if ((placedvalues >> 4) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<0);
				busywork++;
				placedvalues |= (1<<4);
				player1 |= (1<<4);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<26);
				busywork++;
				placedvalues |= (1<<4);
				player2 |= (1<<4);
				counter++;
				update();
			}
		}

		// condition for space 6 (middle right)
		if (switch6()) {
			if ((placedvalues >> 3) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<1);
				busywork++;
				placedvalues |= (1<<3);
				player1 |= (1<<3);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<2);
				busywork++;
				placedvalues |= (1<<3);
				player2 |= (1<<3);
				counter++;
				update();
			}
		}

		// condition for space 7 (bottom left)
		if (switch7()) {
			if ((placedvalues >> 2) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<18);
				busywork++;
				placedvalues |= (1<<2);
				player1 |= (1<<2);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<3);
				busywork++;
				placedvalues |= (1<<2);
				player2 |= (1<<2);
				counter++;
				update();
			}
		}

		// condition for space 8 (bottom middle)
		if (switch8()) {
			if ((placedvalues >> 1) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<17);
				busywork++;
				placedvalues |= (1<<1);
				player1 |= (1<<1);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<21);
				busywork++;
				placedvalues |= (1<<1);
				player2 |= (1<<1);
				counter++;
				update();
			}
		}

		// condition for space 9 (bottom right)
		if (switch9()) {
			if ((placedvalues >> 0) & 1) {
				;
			}
			else if (counter == 1 || counter == 3 || counter == 5 || counter == 7 || counter == 9) {
				FIO0PIN |= (1<<15);
				busywork++;
				placedvalues |= (1<<0);
				player1 |= (1<<0);
				counter++;
				update();
			}
			else if (counter == 2 || counter == 4 || counter == 6 || counter == 8) {
				FIO0PIN |= (1<<22);
				busywork++;
				placedvalues |= (1<<0);
				player2 |= (1<<0);
				counter++;
				update();
			}
		}
	}
}


/*
===============================================================================
Authors: Spencer Garton
		 Elliot Kim
Date: November 30th, 2023

Gallogly College of Engineering, The University of Oklahoma
===============================================================================
*/

#define FIO0DIR (*(volatile unsigned int *)0x2009C000)
#define FIO0PIN (*(volatile unsigned int *)0x2009C014)
#define FIO2DIR (*(volatile unsigned int *)0x2009C040)	// declare GPIO output for display
#define FIO2PIN (*(volatile unsigned int *)0x2009C054)	// declare gpio pin settings
#define PINMODE0 (*(volatile unsigned int *)0x4002C040)
#define PINMODE1 (*(volatile unsigned int *)0x4002C044)
#define PINSEL1 (*(volatile unsigned int *)0x4002C004)
#define DACR (*(volatile unsigned int *)0x4008C000)
#define CCR (*(volatile unsigned int *)0x40024008)	// Clock control register
#define HOUR (*(volatile unsigned int *)0x40024028)	// Hour register
#define MIN (*(volatile unsigned int *)0x40024024)	// Mins register
#define SEC (*(volatile unsigned int *)0x40024020)	// Seconds register
#define ALSEC (*(volatile unsigned int *)0x40024060)	// Alarm Seconds
#define ALMIN (*(volatile unsigned int *)0x40024064)	// Alarm Minutes
#define ALHOUR (*(volatile unsigned int *)0x40024068)	// Alarm Hour
#define ILR (*(volatile unsigned int *)0x40024000)	// Interrupt Location Register
#define AMR (*(volatile unsigned int *)0x40024010)	// Alarm Mask Register

// sweep wait function
void wait(float secs)
{
	volatile int count = secs;
	while (count>0) {
		count--;
	}
}

// seconds wait function
void waitsec(float sec)
{
	volatile int count = sec*3.7e5;
	while (count>0)
		count--;
}

// ===== CHIMES PER HOUR ===== //
// chime tones
void E5()
{
	int D = 4096;
	while (D>0)
	{
		// set pitch to E5
		DACR = (D & 0xffc0) | (1<<16);
		wait(298);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(298);
		D -= 16;
	}
	wait(47424);	// added time to make it a quarter note
}

void D5()
{
	// set pitch to D5
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(337);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(337);
		D -= 16;
	}
	wait(27456);	// added time to make it a quarter note
}

void C5_short()
{
	// set pitch to C5
	// 	quarter note version
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(380);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(380);
		D -= 16;
	}
	wait(5440);	// added time to make it a quarter note
}

void C5_long()
{
	// set pitch to C5
	//	dotted half note version
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(380);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(380);
		D -= 8;
	}
	wait(210880);	// added time to make it a dotted half note
}

void G4_long()
{
	// set pitch to G4
	//	dotted half note version
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(512);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(512);
		D -= 8;
	}
	wait(75712); // added time to make it a dotted half note
}

void G4_short()
{
	// set pitch to G4
	// 	quarter note version
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(512);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(512);
		D -= 32;
	}
	wait(68928);	// added time to make it a quarter note
}

void C4()
{
	// set pitch to C4
	//	whole note version
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(775);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(775);
		D -= 8;
	}
	wait(6400); // extra time to elapse for whole note
}

// Westminster Chimes
void chimes_15()
{
	E5();
	D5();
	C5_short();
	G4_long();
}

void chimes_30()
{
	C5_short();
	E5();
	D5();
	G4_long();
	C5_short();
	D5();
	E5();
	C5_long();
}

void chimes_45()
{
	E5();
	C5_short();
	D5();
	G4_long();
	G4_short();
	D5();
	E5();
	C5_long();
	E5();
	D5();
	C5_short();
	G4_long();
}

void chimes_hour(int hour)
{

	// military time midnight
	if (hour == 0) {
		hour = 12;
	}

	// military time AM/PM adjustment
	else if (hour > 12) {
		hour = hour - 12;
	}

	C5_short();
	E5();
	D5();
	G4_long();
	C5_short();
	D5();
	E5();
	C5_long();
	E5();
	C5_short();
	D5();
	G4_long();
	G4_short();
	D5();
	E5();
	C5_long();

	// hour chimes
	while (hour > 0) {
		C4();
		hour--;
	}
}

// ===== ALARM MELODY =====
void melodyD5()
{
	// set pitch to D5
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(337);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(337);
		D -= 64;
	}
	wait(1864);	// added time to make it a sixteenth note
}

void melodyA4()
{
	// set pitch to A4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(455);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(455);
		D -= 64;
	}
	wait(31824);	// added time to make it an eighth note
}

void melodyAb4()
{
	// set pitch to Ab4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(483);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(483);
		D -= 64;
	}
	wait(28240);	// added time to make it an eighth note
}

void melodyG4()
{
	// set pitch to G4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(512);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(512);
		D -= 128;
	}
	wait(12232);	// added time to make it a sixteenth note
}

void melodyG4_long()
{
	// set pitch to G4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(512);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(512);
		D -= 64;
	}
	wait(24464);	// added time to make it an eighth note
}

void melodyF4()
{
	// set pitch to F4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(577);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(577);
		D -= 128;
	}
	wait(8104);	// added time to make it a sixteenth note
}

void melodyF4_long()
{
	// set pitch to F4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(577);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(577);
		D -= 64;
	}
	wait(16208);	// added time to make it an eighth note
}

void melodyD4()
{
	// set pitch to D4
	int D = 4096;
	while (D>0)
	{
		DACR = (D & 0xffc0) | (1<<16);
		wait(689);
		DACR = (0 & 0xffc0) | (1<<16);
		wait(689);
		D -= 128;
	}
	wait(936);	// added time to make it a sixteenth note
}

// musical function
void melody()
{

	// melody is the first measure of "MEGALOVANIA" by Toby Fox

	melodyD4();
	if ((( FIO0PIN >> 9) & 1) == 1) {	// skips whenever button is pressed
		return 0;
	}
	else {
		melodyD4();
		if ((( FIO0PIN >> 9) & 1) == 1) {	// constantly checks as the note itself can't be interrupted
			return 0;
		}
		else {
			melodyD5();
			if ((( FIO0PIN >> 9) & 1) == 1) {
				return 0;
			}
			else {
				wait(45000);	// sixteenth note rest
				if ((( FIO0PIN >> 9) & 1) == 1) {
					return 0;
				}
				else {
					melodyA4();
					if ((( FIO0PIN >> 9) & 1) == 1) {
						return 0;
					}		
					else {
						wait(45000);	// sixteenth note rest
						if ((( FIO0PIN >> 9) & 1) == 1) {
							return 0;
						}
						else {
							melodyAb4();
							if ((( FIO0PIN >> 9) & 1) == 1) {
								return 0;
							}
							else {
								melodyG4_long();
								if ((( FIO0PIN >> 9) & 1) == 1) {
									return 0;
								}
								else {
									melodyF4_long();
									if ((( FIO0PIN >> 9) & 1) == 1) {
										return 0;
									}
									else {
										melodyD4();
										if ((( FIO0PIN >> 9) & 1) == 1) {
											return 0;
										}
										else {
											melodyF4();
											if ((( FIO0PIN >> 9) & 1) == 1) {
												return 0;
											}
											else {
												melodyG4();
												if ((( FIO0PIN >> 9) & 1) == 1) {
													return 0;
												}
											}
										}
									}
								}
							}
						}
					}			
				}			
			}
		}
	}
}

// LCD Command
void LCDwriteCommand(int command)
{
	FIO2PIN &= ~(0xff);		// Clear previous write
	FIO2PIN |= command;	    // Boom
	FIO0PIN &= ~(1<<23);
	FIO0PIN &= ~(1<<24);
	FIO0PIN |= (1<<16);
	FIO0PIN &= ~(1<<16);
	waitsec(0.0001);
}

// LCD Write
void LCDwriteData(int symbol)
{
	//return symbol;
	FIO2PIN &= ~(0xff);		// Clear previous write
	FIO2PIN |= symbol;	    // Boom
	FIO0PIN &= ~(1<<23);	// Drive RW low
	FIO0PIN |= (1<<24);     //Indicate Data
	FIO0PIN |= (1<<16);	    // Drive E high
	FIO0PIN &= ~(1<<16);	// Drive E low
	waitsec(0.0001);
}

// LCD Initialize with blinking cursor
void initWithBlink(void)
{
	FIO0DIR |= (1<<24);
	FIO0DIR |= (1<<23);
	FIO0DIR |= (1<<16);
	FIO2DIR |= (0xff);
	FIO2PIN &= ~(0xFF);
	waitsec(0.004);
	LCDwriteCommand(0x38);
	LCDwriteCommand(0x06);
	LCDwriteCommand(0x0f);
	LCDwriteCommand(0x01);
	waitsec(0.004);
}

// LCD Initialize with no cursor
void initNoBlink(void)
{
	FIO0DIR |= (1<<24);
	FIO0DIR |= (1<<23);
	FIO0DIR |= (1<<16);
	FIO2DIR |= (0xff);
	FIO2PIN &= ~(0xFF);
	waitsec(0.004);
	LCDwriteCommand(0x38);
	LCDwriteCommand(0x06);
	LCDwriteCommand(0x0c);
	LCDwriteCommand(0x01);
	waitsec(0.004);
}

// Input "menu" function
int numpad()
{

	FIO0PIN &= ~(1<<15);
	FIO0PIN &= ~(1<<17);
	FIO0PIN &= ~(1<<18);
	FIO0PIN &= ~(1<<1);


    while (1) {

    	// initially set first row high
    	FIO0PIN |= (1<<15);

    	if (((FIO0PIN >> 0) & 1) == 1) {
    		while (((FIO0PIN >> 0) & 1) == 1) {
    			;
    		}
       		return '1';
    	}
    	else if (((FIO0PIN >> 6) & 1) == 1) {
    		while (((FIO0PIN >> 6) & 1) == 1) {
    			;
    		}
        	return '2';
    	}
    	else if (((FIO0PIN >> 7) & 1) == 1) {
    		while (((FIO0PIN >> 7) & 1) == 1) {
    			;
    		}
        	return '3';
    	}
    	else if (((FIO0PIN >> 8) & 1) == 1) {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
    			;
    		}
        	return 'A';
    	}
    	else {
	    	// turn off first row, turn on second row
        	FIO0PIN &= ~(1<<15);
        	FIO0PIN |= (1<<17);
    	}
    	if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
    			;
    		}
        	return '4';
    	}
    	else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
    			;
    		}
        	return '5';
    	}
    	else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
    			;
    		}
        	return '6';
    	}
    	else if (((FIO0PIN >> 8) & 1) == 1) {
	        return 'B';
	    }
	    else {
    		// turn off second row, turn on third row
        	FIO0PIN &= ~(1<<17);
        	FIO0PIN |= (1<<18);
    	}
    	if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
    			;
    		}
        	return '7';
    	}
    	else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
    			;
    		}
        	return '8';
    	}
    	else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
    			;
    		}
        	return '9';
    	}
    	else if (((FIO0PIN >> 8) & 1) == 1) {
	        return 'C';
	    }
	    else {
    		// turn off third row, turn on fourth row
        	FIO0PIN &= ~(1<<18);
        	FIO0PIN |= (1<<1);
    	}
    	if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
    			;
    		}
        	return '*';
    	}
    	else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
    			;
    		}
        	return '0';
    	}
    	else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
    			;
    		}
        	return '#';
    	}
    	else if (((FIO0PIN >> 8) & 1) == 1) {
	        return 'D';
	    }
	    else {
    		// turn off fourth row, turn on first row
        	FIO0PIN &= ~(1<<1);
        	FIO0PIN |= (1<<15);
        	break;
    	}
    }
}

// Input "time" function
int decimalNumpad()
{

		FIO0PIN &= ~(1<<15);
		FIO0PIN &= ~(1<<17);
		FIO0PIN &= ~(1<<18);
		FIO0PIN &= ~(1<<1);


	while (1) {

		// initially set first row high
		FIO0PIN |= (1<<15);

	    if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
	    		;
	    	}
	        return 1;
	    }
	    else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
	    		;
	    	}
	        return 2;
	    }
	    else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
	    		;
	    	}
	        return 3;
	    }
	    else if (((FIO0PIN >> 8) & 1) == 1) {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else {
	        FIO0PIN &= ~(1<<15);
	        FIO0PIN |= (1<<17);
	    }
	    if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
	    		;
	    	}
	        return 4;
	    }
	    else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
	    		;
	    	}
	        return 5;
	    }
	    else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
	    		;
	    	}
	        return 6;
	    }
	    else if (((FIO0PIN >> 8) & 1) == 1) {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else {
	        FIO0PIN &= ~(1<<17);
	        FIO0PIN |= (1<<18);
	    }
	    if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
	    		;
	    	}
	        return 7;
	    }
	    else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
	    		;
	    	}
	        return 8;
	    }
	    else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
	    		;
	    	}
	        return 9;
	    }
	    else if (((FIO0PIN >> 8) & 1) == 1) {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else {
	        FIO0PIN &= ~(1<<18);
	        FIO0PIN |= (1<<1);
	    }
	    if (((FIO0PIN >> 0) & 1) == 1) {
	    	while (((FIO0PIN >> 0) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else if (((FIO0PIN >> 6) & 1) == 1) {
	    	while (((FIO0PIN >> 6) & 1) == 1) {
	    		;
	    	}
	        return 0;
	    }
	    else if (((FIO0PIN >> 7) & 1) == 1) {
	    	while (((FIO0PIN >> 7) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else if (((FIO0PIN >> 8) & 1) == 1) {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
	        ;
	    }
	    else {
	        FIO0PIN &= ~(1<<1);
	        FIO0PIN |= (1<<15);
	    }
	}
}

// function for displaying hour input in the 10s place
int returntensHour(void)
{
	int hours = HOUR;
	hours = (hours / 10) % 10;

	if (hours == 1) {
		return '1';
	}
	else if (hours == 2) {
		return '2';
	}
	else if (hours == 3) {
		return '3';
	}
	else if (hours == 4) {
		return '4';
	}
	else if (hours == 5) {
		return '5';
	}
	else if (hours == 6) {
		return '6';
	}
	else if (hours == 7) {
		return '7';
	}
	else if (hours == 8) {
		return '8';
	}
	else if (hours == 9) {
		return '9';
	}
	else if (hours == 0) {
		return '0';
	}
}

// function for displaying hour input in the 1s place
int returnonesHour(void)
{
	int hours = HOUR;
	hours = hours % 10;

	if (hours == 1) {
		return '1';
	}
	else if (hours == 2) {
		return '2';
	}
	else if (hours == 3) {
		return '3';
	}
	else if (hours == 4) {
		return '4';
	}
	else if (hours == 5) {
		return '5';
	}
	else if (hours == 6) {
		return '6';
	}
	else if (hours == 7) {
		return '7';
	}
	else if (hours == 8) {
		return '8';
	}
	else if (hours == 9) {
		return '9';
	}
	else if (hours == 0) {
		return '0';
	}

}

// function for displaying minute input in the 10s place
int returntensMin(void)
{
	int minutes = MIN;
	minutes = (minutes / 10) % 10;

	if (minutes == 1) {
		return '1';
	}
	else if (minutes == 2) {
		return '2';
	}
	else if (minutes == 3) {
		return '3';
	}
	else if (minutes == 4) {
		return '4';
	}
	else if (minutes == 5) {
		return '5';
	}
	else if (minutes == 6) {
		return '6';
	}
	else if (minutes == 7) {
		return '7';
	}
	else if (minutes == 8) {
		return '8';
	}
	else if (minutes == 9) {
		return '9';
	}
	else if (minutes == 0) {
		return '0';
	}
}

// function for displaying minute input in the 1s place
int returnonesMin(void)
{
	int minutes = MIN;
	minutes = minutes % 10;

	if (minutes == 1) {
		return '1';
	}
	else if (minutes == 2) {
		return '2';
	}
	else if (minutes == 3) {
		return '3';
	}
	else if (minutes == 4) {
		return '4';
	}
	else if (minutes == 5) {
		return '5';
	}
	else if (minutes == 6) {
		return '6';
	}
	else if (minutes == 7) {
		return '7';
	}
	else if (minutes == 8) {
		return '8';
	}
	else if (minutes == 9) {
		return '9';
	}
	else if (minutes == 0) {
		return '0';
	}
}

// function for displaying second input in the 1s place
int returnonesSec(void)
{
	int seconds = SEC;
	seconds = seconds % 10;

	if (seconds == 1) {
		return '1';
	}
	else if (seconds == 2) {
		return '2';
	}
	else if (seconds == 3) {
		return '3';
	}
	else if (seconds == 4) {
		return '4';
	}
	else if (seconds == 5) {
		return '5';
	}
	else if (seconds == 6) {
		return '6';
	}
	else if (seconds == 7) {
		return '7';
	}
	else if (seconds == 8) {
		return '8';
	}
	else if (seconds == 9) {
		return '9';
	}
	else if (seconds == 0) {
		return '0';
	}

}

// function for displaying second input in the 10s place
int returntensSec(void)
{
	int seconds = SEC;
	seconds = (seconds / 10) % 10;

	if (seconds == 1) {
		return '1';
	}
	else if (seconds == 2) {
		return '2';
	}
	else if (seconds == 3) {
		return '3';
	}
	else if (seconds == 4) {
		return '4';
	}
	else if (seconds == 5) {
		return '5';
	}
	else if (seconds == 6) {
		return '6';
	}
	else if (seconds == 7) {
		return '7';
	}
	else if (seconds == 8) {
		return '8';
	}
	else if (seconds == 9) {
		return '9';
	}
	else if (seconds == 0) {
		return '0';
	}

}

// function for manual second input for time
int inputSec(void)
{
	int seconds = 00;
	int tens;

	tens = decimalNumpad();

	// the display will never display a 6 or higher in
	//	the 10s place for seconds
	while (tens > 5) {
		tens = decimalNumpad();
	}

	LCDwriteData(numbertochar(tens));

	int ones;
	ones = decimalNumpad();

	LCDwriteData(numbertochar(ones));

	tens = tens * 10;
	seconds = tens + ones;
	SEC = seconds;
}

// function for manual minute input for time
int inputMin(void)
{
	int minutes = 00;
	int tens;
	tens = decimalNumpad();

	// the display will never display a 6 or higher in
	//	the 10s place for minutes
	while (tens > 5) {
		tens = decimalNumpad();
	}

	LCDwriteData(numbertochar(tens));

	int ones;
	ones = decimalNumpad();

	LCDwriteData(numbertochar(ones));

	tens = tens * 10;
	minutes = tens + ones;
	MIN = minutes;
}

// function for manual hour input for time
int inputHour(void)
{
	int hour = 00;
	int tens;
	tens = decimalNumpad();

	// the display will never display a 3 or higher in
	//	the 10s place for hours due to military time
	while (tens > 2) {
		tens = decimalNumpad();
	}

	LCDwriteData(' ');
	LCDwriteData(' ');
	LCDwriteData(' ');
	LCDwriteData(' ');
	LCDwriteData(' ');
	LCDwriteData(' ');

	LCDwriteData(numbertochar(tens));

	int ones;
	ones = decimalNumpad();

	// condition where if the 10s place is a 2, 
	//	the 1s place will never be greater than a 3
	//	due to military clocks only going from 00 - 23
	if (tens == 2) {
		while (ones > 3) {
			ones = decimalNumpad();
		}
	}
	else {
		;
	}

	LCDwriteData(numbertochar(ones));

	tens = tens * 10;
	hour = tens + ones;
	HOUR = hour;
}

// function for manual alarm time input
int inputAlarm(void)
{

	// we only want to check
	//	seconds, minutes, and hours
	AMR = 0b11111000;

	int hourtens = decimalNumpad();

	// the display will never display a 3 or higher in
	//	the 10s place for hours due to military time
	while (hourtens > 2) {
		hourtens = decimalNumpad();
	}

	LCDwriteData(numbertochar(hourtens));
	int hourones = decimalNumpad();

	// condition where if the 10s place is a 2, 
	//	the 1s place will never be greater than a 3
	//	due to military clocks only going from 00 - 23
	if (hourtens == 2) {
		while (hourones > 3) {
			hourones = decimalNumpad();
		}
	}
	else {
		;
	}

	LCDwriteData(numbertochar(hourones));
	LCDwriteData(':');
	// set the alarm hour
	ALHOUR = hourtens * 10 + hourones;
	int mintens = decimalNumpad();

	// the display will never display a 6 or higher in
	//	the 10s place for minutes
	while (mintens > 5) {
		mintens = decimalNumpad();
	}

	LCDwriteData(numbertochar(mintens));
	int minones = decimalNumpad();

	LCDwriteData(numbertochar(minones));
	LCDwriteData(':');
	// set the alarm minute
	ALMIN = mintens * 10 + minones;
	int sectens = decimalNumpad();

	// the display will never display a 6 or higher in
	//	the 10s place for seconds
	while (sectens > 5) {
		sectens = decimalNumpad();
	}

	LCDwriteData(numbertochar(sectens));
	int secones = decimalNumpad();
	LCDwriteData(numbertochar(secones));
	// set the alarm second
	ALSEC = sectens * 10 + secones;

}

// this is to return an ascii character for a
//	binary/decimal number
int numbertochar(int value) {

	if (value == 0) {
		return '0';
	}
	else if (value == 1) {
		return '1';
	}
	else if (value == 2) {
		return '2';
	}
	else if (value == 3) {
		return '3';
	}
	else if (value == 4) {
		return '4';
	}
	else if (value == 5) {
		return '5';
	}
	else if (value == 6) {
		return '6';
	}
	else if (value == 7) {
		return '7';
	}
	else if (value == 8) {
		return '8';
	}
	else if (value == 9) {
		return '9';
	}
}

// main function to run the whole thang
int main() {

	// outputs on keypad
	FIO0DIR |= (1<<15);
	FIO0DIR |= (1<<17);
	FIO0DIR |= (1<<18);
	FIO0DIR |= (1<<1);


	// inputs on keypad
	FIO0DIR &= ~(1<<0);
	FIO0DIR &= ~(1<<6);
	FIO0DIR &= ~(1<<7);
	FIO0DIR &= ~(1<<8);

	PINMODE0 |= (1<<19) | (1<<18);	// Set pin 5 pull-down

	PINMODE1 |= (1<<21) | (1<<20);	// Set pin 18 pull-down

	PINMODE0 |= (1<<1) | (1<<0);	// Set pull-down for the keypad inputs
	PINMODE0 |= (1<<12) | (1<<13);
	PINMODE0 |= (1<<14) | (1<<15);
	PINMODE0 |= (1<<16) | (1<<17);


	PINSEL1 |= (1<<21);	// set output decay

	FIO0DIR |= (1<<24);	// Set ports for LCD display
	FIO0DIR |= (1<<23);
	FIO0DIR |= (1<<16);
	FIO2DIR |= (0xff);
	initNoBlink();
	while(1)
	{
		CCR = 1;
		initNoBlink();

		// these blank functions are to make the display
		//	prettier 
		for (int i = 0 ; i<6 ; i++) {
			LCDwriteData(' ');
		}

		// display current time
		LCDwriteData(returntensHour());
		LCDwriteData(returnonesHour());
		LCDwriteData(':');
		LCDwriteData(returntensMin());
		LCDwriteData(returnonesMin());
		LCDwriteData(':');
		LCDwriteData(returntensSec());
		LCDwriteData(returnonesSec());

		for (int i = 0 ; i<10 ; i++) {
			LCDwriteData(' ');
		}

		// display "CURRENT TIME"
		LCDwriteData('C');
		LCDwriteData('U');
		LCDwriteData('R');
		LCDwriteData('R');
		LCDwriteData('E');
		LCDwriteData('N');
		LCDwriteData('T');
		LCDwriteData(' ');
		LCDwriteData('T');
		LCDwriteData('I');
		LCDwriteData('M');
		LCDwriteData('E');

		for (int i = 0 ; i<4 ; i++) {
			LCDwriteData(' ');
		}

		// Westminster Chimes
		if ((MIN == 15) && (SEC == 00)) {
			chimes_15();
		}
		else if ((MIN == 30) && (SEC == 00)) {
			chimes_30();
		}
		else if ((MIN == 45) && (SEC == 00)) {
			chimes_45();
		}
		else if ((MIN == 00) && (SEC == 00)) {
			chimes_hour(HOUR);
		}

		// Check the ILR rising edge as it'll become a 1
		//	whenever the clock time and alarm time match
		//	and when it does, the alarm melody plays
		if (((ILR >> 1) & 1) == 1) {
			while (1) {
				melody();
				if ((( FIO0PIN >> 9) & 1) == 1) { // CLEAR whenever button is pressed
					ILR = 0b10;
					break;
				}
			}
		}
		else {
			;
		}


		// condition to show the alarm time
		if (numpad() == 'B') {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
			initNoBlink();
			int hourtens = (ALHOUR / 10) % 10;
			int hourones = ALHOUR % 10;
			int mintens = (ALMIN / 10) % 10;
			int minones = (ALMIN % 10);
			int sectens = (ALSEC / 10) % 10;
			int secones = ALSEC % 10;

			for (int i = 0 ; i<6 ; i++) {
				LCDwriteData(' ');
			}

			// displays the alarm time
			LCDwriteData(numbertochar(hourtens));
			LCDwriteData(numbertochar(hourones));
			LCDwriteData(':');
			LCDwriteData(numbertochar(mintens));
			LCDwriteData(numbertochar(minones));
			LCDwriteData(':');
			LCDwriteData(numbertochar(sectens));
			LCDwriteData(numbertochar(secones));

			for (int i = 0 ; i<11 ; i++) {
				LCDwriteData(' ');
			}

			// displays "ALARM TIME"
			LCDwriteData('A');
			LCDwriteData('L');
			LCDwriteData('A');
			LCDwriteData('R');
			LCDwriteData('M');
			LCDwriteData(' ');
			LCDwriteData('T');
			LCDwriteData('I');
			LCDwriteData('M');
			LCDwriteData('E');

			for (int i = 0 ; i<2 ; i++) {
				LCDwriteData(' ');
			}

			// waits 3 seconds so that the user knows
			//	what the alarm time is
			waitsec(3);
		}

		// condition to set time
		else if (numpad() == 'C') {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
			initWithBlink();

			for (int i = 0 ; i<26 ; i++) {
				LCDwriteData(' ');
			}

			// displays "SET TIME"
			LCDwriteData('S');
			LCDwriteData('E');
			LCDwriteData('T');
			LCDwriteData(' ');
			LCDwriteData('T');
			LCDwriteData('I');
			LCDwriteData('M');
			LCDwriteData('E');

			for (int i = 0 ; i<6 ; i++) {
				LCDwriteData(' ');
			}

			// functions for inputting the time
			inputHour();
			LCDwriteData(':');
			inputMin();
			LCDwriteData(':');
			inputSec();
		}

		// condition to set alarm time
		else if (numpad() == 'D') {
	    	while (((FIO0PIN >> 8) & 1) == 1) {
	    		;
	    	}
			initWithBlink();

			for (int i = 0 ; i<3 ; i++) {
				LCDwriteData(' ');
			}

			// displays "SET ALARM TIME"
			LCDwriteData('S');
			LCDwriteData('E');
			LCDwriteData('T');
			LCDwriteData(' ');
			LCDwriteData('A');
			LCDwriteData('L');
			LCDwriteData('A');
			LCDwriteData('R');
			LCDwriteData('M');
			LCDwriteData(' ');
			LCDwriteData('T');
			LCDwriteData('I');
			LCDwriteData('M');
			LCDwriteData('E');

			for (int i = 0 ; i<9 ; i++) {
				LCDwriteData(' ');
			}

			// functions for inputting the alarm time
			inputAlarm();
		}
		else {
			;
		}

	}

}

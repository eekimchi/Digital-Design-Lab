/*
===============================================================================
 Name        : SK_EK_Assignment_4.c
 Author      : $(Spencer Garton and Elliot Kim)
 Description : This is our code for Assignment 4.
===============================================================================
*/
// Define registers for SCL0/SDA0
#define PINSEL1 (*(volatile unsigned int *)0x4002C004)
// Define registers from I2C part 2 pg 8
#define PCLKSEL0 (*(volatile unsigned int *)0x400FC1A8)
#define I2C0SCLH (*(volatile unsigned int *)0x4001C010)
#define I2C0SCLL (*(volatile unsigned int *)0x4001C014)
#define I2C0CONSET (*(volatile unsigned int *)0x4001C000)
#define I2C0CONCLR (*(volatile unsigned int *)0x4001C018)
#define I2C0DAT (*(volatile unsigned int *)0x4001C008)

// wait function
void wait(float secs)
{
	volatile int count = secs*3.7e5;
	while (count>0) {
		count--;
	}
}

// Define start function
void start(void){
	I2C0CONSET = (1<<3);
	I2C0CONSET = (1<<5);
	I2C0CONCLR = (1<<3);
	while (((I2C0CONSET >> 3) & 1) == 0){
		;
	}
	I2C0CONCLR = (1<<5);
}

// Define restart function
void restart(void){
	I2C0CONSET = (1<<5);
	I2C0CONCLR = (1<<3);
	while (((I2C0CONSET >> 3) & 1) == 0){
		;
	}
	I2C0CONCLR = (1<<5);
}

// Define stop function
void stop(void){
	I2C0CONSET = (1<<4);
	I2C0CONCLR = (1<<3);
	while (((I2C0CONSET >> 4) & 1) == 1){
		;
	}
}

// Define Read Function
int read(int ack){
	int data;
    if (ack == 0) {
        I2C0CONSET = (1<<2);
    }
    else {
    	I2C0CONCLR = (1<<2);
    }
    I2C0CONCLR = (1<<3);
	while ((I2C0CONSET & (1<<3)) == 0){
		;
	}
	data = I2C0DAT;
    return data;
}

// Define Write Function
void write(int writtendata){
    I2C0DAT = writtendata;
    I2C0CONCLR = (1<<3);
    while (((I2C0CONSET >> 3) & 1) == 0){
            ;
        }
}

// Different cases for what to display on the 8-segment
int secondplace(int symbol)	// tens place
{
	switch (symbol) {
		case 0: return 0b11111100; // number 0
		case 1: return 0b01100000; // number 1
		case 2: return 0b11011010; // number 2
		case 3: return 0b11110010; // number 3
		case 4: return 0b01100110; // number 4
		case 5: return 0b10110110; // number 5
		case 6: return 0b10111110; // number 6
		case 7: return 0b11100000; // number 7
		case 8: return 0b11111110; // number 8
		case 9: return 0b11110110; // number 9
	}
	return 0;
}

int firstplace(int symbol)	// ones place
{
	switch (symbol) {
		case 0: return 0b00111111; // number 0
		case 1: return 0b00000110; // number 1
		case 2: return 0b01011011; // number 2
		case 3: return 0b01001111; // number 3
		case 4: return 0b01100110; // number 4
		case 5: return 0b01101101; // number 5
		case 6: return 0b01111101; // number 6
		case 7: return 0b00000111; // number 7
		case 8: return 0b01111111; // number 8
		case 9: return 0b01101111; // number 9
	}
	return 0;
}

/*
int TemptoDigital(int binaryhex) {
	int celsius = 0;
	if (((binaryhex >> 0) & 1) == 1) {
		celsius = celsius + 1;
	}
	if (((binaryhex >> 1) & 1) == 1) {
		celsius = celsius + 2;
	}
	if (((binaryhex >> 2) & 1) == 1) {
		celsius = celsius + 4;
	}
	if (((binaryhex >> 3) & 1) == 1) {
		celsius = celsius + 8;
	}
	if (((binaryhex >> 4) & 1) == 1) {
		celsius = celsius + 16;
	}
	if (((binaryhex >> 5) & 1) == 1) {
		celsius = celsius + 32;
	}
	if (((binaryhex >> 6) & 1) == 1) {
		celsius = celsius + 64;
	}
	return celsius;
}
*/

int avgCtoF(int previousC, int currentC){
	int fahrenheit = (((previousC + currentC) * 9) + 320)/10.0;
	return fahrenheit;
}

int main(void){

	I2C0CONCLR = (1<<6);
	I2C0CONSET = (1<<6);

	PINSEL1 &= ~(1<<23); // Get 01 into bit 23,22 for SDA0
	PINSEL1 |= (1<<22);

	PINSEL1 &= ~(1<<25); // Get 01 into bit 25,25 for SCL0
	PINSEL1 |= (1<<24);

	I2C0SCLH = 6;
	I2C0SCLL = 5;

	// Write register A of IO extender as output
	start();
	write(0b01000000);
	write(0x00);
	write(0b00000000);
	stop();

	// Write register B of IO extender as output, bit 7 input
	start();
	write(0b01000000);
	write(0x01);
	write(0b10000000);
	stop();

	// Declare counter to 0 outside of loop
	int unitcounter = 0;

	while (1) {

		int tenstemp, onestemp;
		int celsius1, celsius2, fahrenheit;
		int data, binaryhex, button;

		// Read information from the temp sensor, address 0b1001010, WR bit 1 for read
    	start();
    	write(0b10010100);
    	write(0x00);
    	start();
    	write(0b10010101);
    	binaryhex = read(1);
    	stop();

    	// Read information from the temp sensor, address 0b0100000
    	start();
    	write(0b01000000);
    	write(0x13);
    	restart();	// switch is interfaced, so don't want to clear with start();
    	write(0b01000001);
    	button = read(1);
    	stop();

    	// Determine if fahrenheit or celsius
    	if (((button >> 7) & 1) == 1) {
    		unitcounter++;
    		while(((button >> 7) & 1) == 1){
    			start();
    			write(0b01000000);
    			write(0x13);
    			restart();
    			write(0b01000001);
    			button = read(1);
    			stop();
    		}
    	}

		// condition for Celsius
    	if (unitcounter == 0){
    		celsius1 = binaryhex;
			tenstemp = celsius1/10;
			onestemp = celsius1 - tenstemp*10;
    	}

		// condition for Fahrenheit
    	if (unitcounter == 1){
			celsius1 = binaryhex;
			wait(0.05); // wait long enough to read the next temp

	    	start();
	    	write(0b10010100);
	    	write(0x00);
	    	start();
	    	write(0b10010101);
	    	binaryhex = read(1);
	    	stop();

			celsius2 = binaryhex;
			fahrenheit = avgCtoF(celsius1, celsius2);
			tenstemp = fahrenheit/10;
			onestemp = fahrenheit - tenstemp*10;

			wait(0.05);
    	}

    	if(unitcounter > 1){
    		unitcounter = 0;
    	}

		// Write information to tens place of IO extender
		start();
		write(0b01000000);
		write(0x12);
		write(secondplace(tenstemp));
		stop();

		// Write information to ones place of IO extender
		start();
		write(0b01000000);
		write(0x13);
		write(firstplace(onestemp));
		stop();

		wait(0.05);
	}

	return 0;
}

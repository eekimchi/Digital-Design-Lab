/*
===============================================================================
 Name        : SG_EK_Assignment_5.c
 Author      : Spencer Garton & Elliot Kim
 Version     :
 Copyright   : $(copyright)
 Description : This is our code for assignment 5
===============================================================================
*/

#define FIO0DIR (*(volatile unsigned int *)0x2009C000)
#define FIO0PIN (*(volatile unsigned int *)0x2009C014)
#define PINMODE0 (*(volatile unsigned int *)0x4002C040)
#define PINMODE1 (*(volatile unsigned int *)0x4002C044)
#define PINSEL1 (*(volatile unsigned int *)0x4002C004)
#define DACR (*(volatile unsigned int *)0x4008C000)

// wait function
void wait(float secs)
{
	volatile int count = secs;
	while (count>0) {
		count--;
	}
}

int main(void) {

	PINMODE0 |= (1<<19) | (1<<18); // Set pin 5 pull down

	PINMODE1 |= (1<<21) | (1<<20);

	PINSEL1 |= (1<<21); //set output decay

	int D = 4096;

	while (1) {

		D = 4096;

		if (((FIO0PIN >> 9) & 1) == 1) {

			while (D>0) {
				DACR = (D & 0xffc0) | (1<<16);
				wait(281);
				DACR = (0 & 0xffc0) | (1<<16);
				wait(281);
				D -= 8;

				if (((FIO0PIN >> 9) & 1) == 0) {
					break;
				}
			}

			while (((FIO0PIN >> 9) & 1) == 1) {
				;
			}

			if (((FIO0PIN >> 9) & 1) == 0) {

				D = 4096;

				while (D>0) {
					DACR = (D & 0xffc0) | (1<<16);
					wait(337);
					DACR = (0 & 0xffc0) | (1<<16);
					wait(337);
					D -= 8;

					if (((FIO0PIN >> 9) & 1) == 1) {
						break;
					}
				}
			}
		}





//		if (D <= 0){
//			D = 16*16*16;
//		}

	//no touchy
	}
    return 0;
}

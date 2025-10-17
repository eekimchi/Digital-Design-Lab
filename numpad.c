
// port 0 bit 15 is wire 1
// port 0 bit 17 is wire 2
// bit 18 is wire 3
// bit 1 is wire 4
// bit 0 is wire 5
// bit 6 is wire 6
// bit 7 is wire 7
// bit 8 is wire 8


// outputs
FIO0DIR |= (1<<15);
FIO0DIR |= (1<<17);
FIO0DIR |= (1<<18);
FIO0DIR |= (1<<1);

// inputs
FIO0DIR &= ~(1<<0);
FIO0DIR &= ~(1<<6);
FIO0DIR &= ~(1<<7);
FIO0DIR &= ~(1<<8);


int numpad() {

    while (1) {
    // initially set first row high
    FIO0PIN |= (1<<15);
    if (((FIO0PIN >> 0) & 1) == 1) {
        return '1';
    }
    else if (((FIO0PIN >> 6) & 1) == 1) {
        return '2';
    }
    else if (((FIO0PIN >> 7) & 1) == 1) {
        return '3';
    }
    else if (((FIO0PIN >> 8) & 1) == 1) {
        return 'A';
    }
    else {
        FIO0PIN &= ~(1<<15);
        FIO0PIN |= (1<<17);
    }
    if (((FIO0PIN >> 0) & 1) == 1) {
        return '4';
    }
    else if (((FIO0PIN >> 6) & 1) == 1) {
        return '5';
    }
    else if (((FIO0PIN >> 7) & 1) == 1) {
        return '6';
    }
    else if (((FIO0PIN >> 8) & 1) == 1) {
        return 'B';
    }
    else {
        FIO0PIN &= ~(1<<17);
        FIO0PIN |= (1<<18);
    }
    if (((FIO0PIN >> 0) & 1) == 1) {
        return '7';
    }
    else if (((FIO0PIN >> 6) & 1) == 1) {
        return '8';
    }
    else if (((FIO0PIN >> 7) & 1) == 1) {
        return '9';
    }
    else if (((FIO0PIN >> 8) & 1) == 1) {
        return 'C';
    }
    else {
        FIO0PIN &= ~(1<<18);
        FIO0PIN |= (1<<1);
    }
    if (((FIO0PIN >> 0) & 1) == 1) {
        return '*';
    }
    else if (((FIO0PIN >> 6) & 1) == 1) {
        return '0';
    }
    else if (((FIO0PIN >> 7) & 1) == 1) {
        return '#';
    }
    else if (((FIO0PIN >> 8) & 1) == 1) {
        return 'D';
    }
    else {
        FIO0PIN &= ~(1<<1);
        FIO0PIN |= (1<<15);
    }
    }
}

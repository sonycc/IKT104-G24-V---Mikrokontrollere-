// buttonFuncs.cpp


#include "buttonFuncs.h"
#include "alarm.h"
#include "helperFuncs.h"


// Definition of external variables
volatile bool buttonUP = false;
volatile bool buttonDOWN = false;
volatile bool buttonLEFT = false;
volatile bool buttonRIGHT = false;
volatile bool buttonSWAP = false;


InterruptIn upButton(D1, PullDown);
InterruptIn downButton(D2, PullDown);
InterruptIn leftButton(D4, PullDown);
InterruptIn rightButton(D5, PullDown);
InterruptIn screenButton(BUTTON1, PullUp);

void setbuttonUP() {
    buttonUP = true;
    if (alarm) {
        alarm->buttonUP = true;  // Update the flag in the Alarm object
    }
}

void setbuttonDOWN() {
    buttonDOWN = true;
    if (alarm) {
        alarm->buttonDOWN = true;  // Update the flag in the Alarm object
    }
}

void setbuttonLEFT() {
    buttonLEFT = true;
    if (alarm) {
        alarm->buttonLEFT = true;  // Update the flag in the Alarm object
    }
}

void setbuttonRIGHT() {
    buttonRIGHT = true;
    if (alarm) {
        alarm->buttonRIGHT = true;  // Update the flag in the Alarm object
    }
}

void setbuttonSWAP() {
    buttonSWAP = true;
    screen = static_cast<Screen>(screen + 1);  // Increment the screen
    if (screen == SCREEN_COUNT) {
        screen = CLOCK_SCREEN;  // Wrap around to the clock screen
    }
}

void initializeButtonInterrupts() {
    upButton.rise(&setbuttonUP);
    downButton.rise(&setbuttonDOWN);
    leftButton.rise(&setbuttonLEFT);
    rightButton.rise(&setbuttonRIGHT);
    screenButton.rise(&setbuttonSWAP);
}

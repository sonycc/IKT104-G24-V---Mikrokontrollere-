#include "buttonFuncs.h"
#include "alarm.h"
#include "helperFuncs.h"
#include "mbed.h"

volatile bool buttonUP;
volatile bool buttonDOWN;
volatile bool buttonLEFT;
volatile bool buttonRIGHT;
volatile bool buttonSWAP;

InterruptIn upButton(D1, PullDown);
InterruptIn downButton(D2, PullDown);
InterruptIn leftButton(D4, PullDown);
InterruptIn rightButton(D5, PullDown);
InterruptIn screenButton(BUTTON1, PullUp);

EventQueue buttonQueue;
Thread buttonThread;

void postButtonUP() {
    buttonQueue.call(setbuttonUP);
}

void postButtonDOWN() {
    buttonQueue.call(setbuttonDOWN);
}

void postButtonLEFT() {
    buttonQueue.call(setbuttonLEFT);
}

void postButtonRIGHT() {
    buttonQueue.call(setbuttonRIGHT);
}

void postButtonSWAP() {
    buttonQueue.call(setbuttonSWAP);
}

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
    upButton.rise(&postButtonUP);
    downButton.rise(&postButtonDOWN);
    leftButton.rise(&postButtonLEFT);
    rightButton.rise(&postButtonRIGHT);
    screenButton.rise(&postButtonSWAP);
    buttonThread.start(callback(&buttonQueue, &EventQueue::dispatch_forever));
}

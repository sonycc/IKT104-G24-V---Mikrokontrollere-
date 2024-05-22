// buttonFuncs.h
#ifndef BUTTONFUNCS_H
#define BUTTONFUNCS_H

#include "mbed.h"

// Forward declaration of Alarm and Screen types
class Alarm;

extern volatile bool buttonUP;
extern volatile bool buttonDOWN;
extern volatile bool buttonLEFT;
extern volatile bool buttonRIGHT;
extern volatile bool buttonSWAP;

extern Alarm* alarm; // Declare external reference to alarm object

void setbuttonUP();
void setbuttonDOWN();
void setbuttonLEFT();
void setbuttonRIGHT();
void setbuttonSWAP();

// Interrupt button initialization
extern InterruptIn upButton;
extern InterruptIn downButton;
extern InterruptIn leftButton;
extern InterruptIn rightButton;
extern InterruptIn screenButton;

// Function to initialize button interrupts
void initializeButtonInterrupts();



#endif

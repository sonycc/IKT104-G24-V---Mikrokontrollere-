/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"
#include <cstdint>
#include <cstdio>
#include <string>
#include <time.h>
#include <iostream>


Timeout t;
PwmOut buzzer(D10);

I2C lcdI2C(D14, D15); 
DFRobot_RGBLCD1602 lcd(&lcdI2C); // Note: If you are using display V1.0, you will need to add RGB_ADDRESS_V10_7BIT as second parameter


InterruptIn SSbutton(D0); // Button Pin
InterruptIn resetbutton(D1); // Button Pin
InterruptIn addbutton(D8); // Button Pin
InterruptIn subbutton(D9); // Button Pin

volatile bool SSbuttonPressed = false;
volatile bool resetbuttonPressed = false;
volatile bool addbuttonPressed = false;
volatile bool subbuttonPressed = false;

volatile bool timerRunning = false;
volatile bool timeChange = false;
const int32_t STANDARDTIME_MS = 600;
volatile int32_t TIMELEFT_MS = 600;




void BUZZIN() {
    timerRunning = false;
    TIMELEFT_MS = 0;
    buzzer.period(2.0 / 1000);      // Set frequency to 1 kHz
    buzzer.write(0.5);              // 50% duty cycle
    thread_sleep_for(2000);         // Sound for 2 seconds
    buzzer.write(0);                // Turn off the buzzer
}

void updateDisplay(){
    lcd.clear();
    lcd.printf("Time left: ");
    lcd.setCursor(0, 1);
    if (timerRunning) {
        TIMELEFT_MS = static_cast<float>(duration_cast<std::chrono::milliseconds>(t.remaining_time()).count()) / 1000.0;
        lcd.printf("%.2f Seconds", TIMELEFT_MS / 10.0);

    }
    else {
        lcd.printf("%.2f Seconds", TIMELEFT_MS / 10.0);
    }
}


void timeChanger() {
    if (!timerRunning){
        if (timeChange) {
            if (TIMELEFT_MS < 0) {
                t.detach();
                BUZZIN();
                return;
            }
            else {
            t.attach(&BUZZIN, TIMELEFT_MS); 
            }
        }
        t.detach();
        return;
    }

    if (TIMELEFT_MS > 0 && timeChange) {
        t.attach(&BUZZIN, TIMELEFT_MS); 
    }
}


void SSbutton_ISR() {
    SSbuttonPressed = true;

    if (timerRunning) {
        TIMELEFT_MS = static_cast<float>(duration_cast<std::chrono::milliseconds>(t.remaining_time()).count()) / 1000.0;
    }
    timerRunning = !timerRunning;


    timeChange = true;

}
void resetbutton_ISR() {
    resetbuttonPressed = true;
    TIMELEFT_MS = STANDARDTIME_MS;
    timerRunning = false;
    timeChange = true;
}
void addbutton_ISR() {
    addbuttonPressed = true;
    if (timerRunning) {
        TIMELEFT_MS = static_cast<float>(duration_cast<std::chrono::milliseconds>(t.remaining_time()).count()) / 1000.0;
    }
    TIMELEFT_MS += 50;
    timeChange = true;

}
void subbutton_ISR() {
    subbuttonPressed = true;
    if (timerRunning) {
        TIMELEFT_MS = static_cast<float>(duration_cast<std::chrono::milliseconds>(t.remaining_time()).count()) / 1000.0;
    }
    TIMELEFT_MS -= 50;
    timeChange = true;

}






int main(){

     // Attach interrupt handlers to falling edges
    SSbutton.fall(&SSbutton_ISR);
    resetbutton.fall(&resetbutton_ISR);
    addbutton.fall(&addbutton_ISR);
    subbutton.fall(&subbutton_ISR);

    //BUZZIN();
    //thread_sleep_for(1000); // check the value every second


    while (TIMELEFT_MS > 0) {
        timeChanger();
        updateDisplay();

        thread_sleep_for(100); // give the screen a break
    }
    return 0;
}

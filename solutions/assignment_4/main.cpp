/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"
#include <cstdint>
#include <cstdio>
#include <time.h>

//#include <cstdio>


InterruptIn button1(BUTTON1); // Button Pin
InterruptIn button2(D1); // Button Pin

Timer t;


volatile bool button1Pressed = false;
volatile bool button2Pressed = false;




// Watchdog timer with a timeout of 10 seconds
const uint32_t TIMEOUT_MS = 10000;   //Watchdog timer
volatile bool STOPWATCHRUNNING = false;




// Interrupt service routine for Button 1
void button1_ISR() {
    button1Pressed = true;
}

// Interrupt service routine for Button 2
void button2_ISR() {
    button2Pressed = true;
}

int main(){
 // Attach interrupt handlers to falling edges
    button1.fall(&button1_ISR);
    button2.fall(&button2_ISR);

    I2C lcdI2C(D14, D15); 
    DFRobot_RGBLCD1602 lcd(&lcdI2C); // Note: If you are using display V1.0, you will need to add RGB_ADDRESS_V10_7BIT as second parameter
    lcd.init(); lcd.display(); lcd.printf("Hello World!");

    Watchdog &watchdog = Watchdog::get_instance();


    while (1) {
        // Check if Button 1 was pressed
        if (button1Pressed) {
            printf("Button 1 pressed!\n");
            lcd.clear();
            lcd.printf("Button 1 pressed!\n");
            button1Pressed = false;  // Reset the flag

            if (!STOPWATCHRUNNING) {
                STOPWATCHRUNNING = true;
                t.start();
                watchdog.start(TIMEOUT_MS);
            }
            else {
                STOPWATCHRUNNING = false;
                t.stop();
                watchdog.stop();
            }
        }

        // Check if Button 2 was pressed
        if (button2Pressed) {
            printf("Button 2 pressed!\n");

            button2Pressed = false;  // Reset the flag

            watchdog.kick();
        }


            lcd.clear();
            lcd.printf("Time %.2f Sec\n", static_cast<float>(duration_cast<std::chrono::milliseconds>(t.elapsed_time()).count()) / 1000.0);



        thread_sleep_until(100);  // Add a small delay to the loop
    }

}

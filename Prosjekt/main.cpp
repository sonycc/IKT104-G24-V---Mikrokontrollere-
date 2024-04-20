/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mbed.h"
//ip
//json
//rgb display



// Blinking rate in milliseconds
#define BLINKING_RATE     500ms


int main()
{
    // Initialise the digital pin LED1 as an output
#ifdef LED1
    DigitalOut led(LED1);
#else
    bool led;
#endif

    while (true) {
        led = !led;
        ThisThread::sleep_for(BLINKING_RATE);
    }
}


void IPGeolocation(){
    //http://ip-api.com/json/
}

void getWeatherForecast(float latitude, float longditude){
    //  https://api.met.no
    //  /weatherapi/locationforecast/2.0/compact
    //  ?lat="latitude"&lon="longditude"
}


void clock_1(){

}
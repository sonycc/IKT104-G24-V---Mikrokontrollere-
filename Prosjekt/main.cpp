/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file main.cpp
    * @author Sondre KK

 */

#include "mbed.h"
#include <cstdio>


//ip

//JSON
#include "json.hpp"
using json = nlohmann::json;

//RGB LCD
I2C lcdI2C(D14, D15); 
DFRobot_RGBLCD1602 lcd(&lcdI2C); // Note: If you are using display V1.0, you will need to add RGB_ADDRESS_V10_7BIT as second parameter

//Humidity and Temperature
DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts221(&i2c);

#include "geolocation.h"
#include "alarm.h"
#include "clock.h"
#include "newsfeed.h"
#include "weather.h"
#include "temphum.h"











int main()
{
    while (true) {
        IPGeolocation();
        printf("Test\n");
        ThisThread::sleep_for(1s);
    }
}






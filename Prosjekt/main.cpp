/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file main.cpp
    * @author SondreKK

 */

#include "mbed.h"
#include <cstdio>
#include <iostream>



//ip

//JSON
#include "json.hpp"
using json = nlohmann::json;

//RGB LCD
I2C lcdI2C(D14, D15); 
DFRobot_RGBLCD1602 lcd(&lcdI2C);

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
        GetInitialInformation();
        printf("Test\n");
        ThisThread::sleep_for(1s);
    }
}






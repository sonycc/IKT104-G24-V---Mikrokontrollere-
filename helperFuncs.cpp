/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file helperFuncs.H
    * @author SondreKK

 */

#include "helperFuncs.h"


//define default screen to boot
Screen screen = CLOCK_SCREEN;


//output enum value
const char* screenToString(Screen screen) {
    switch(screen) {
        case CLOCK_SCREEN:
            return "CLOCK_SCREEN";
        case ALARM_SCREEN:
            return "ALARM_SCREEN";
        case TEMPHUM_SCREEN:     
            return "TEMPHUM_SCREEN";
        case WEATHER_SCREEN:
            return "WEATHER_SCREEN";
        case CITY_INPUT_SCREEN:
            return "CITY_INPUT_SCREEN";
        case NEWSFEED_SCREEN: 
            return "NEWSFEED_SCREEN";
        default:
            return "UNKNOWN_SCREEN";
    }
}



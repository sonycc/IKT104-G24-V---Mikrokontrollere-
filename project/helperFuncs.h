/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file helperFuncs.H
    * @author SondreKK

 */

#ifndef HELPERFUNCS_H
#define HELPERFUNCS_H

#include <string>


//enum to store what screen we're on
enum Screen {
    CLOCK_SCREEN,
    ALARM_SCREEN,
    TEMPHUM_SCREEN,
    WEATHER_SCREEN,
    CITY_INPUT_SCREEN,
    NEWSFEED_SCREEN,
    SCREEN_COUNT
};

//init default screen
extern Screen screen;


//Fuunction to convert the Screen enum to a readable string, only used for debug.
const char* screenToString(Screen screen);


std::string weatherConditionToString(std::string condition);

#endif // HELPERFUNCS_H

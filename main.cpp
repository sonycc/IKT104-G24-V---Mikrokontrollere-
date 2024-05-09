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
#include "DFRobot_RGBLCD1602.h"
I2C lcdI2C(D14, D15); 
DFRobot_RGBLCD1602 lcd(&lcdI2C);

//Humidity and Temperature
/*
#include "HTS221Sensor.h"
DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts221(&i2c);
*/


#include "geolocation.h"
#include "alarm.h"
#include "clock.h"
#include "newsfeed.h"
#include "weather.h"
#include "temphum.h"


InterruptIn setButton(PA_10);  
InterruptIn incHourButton(PB_3);  
InterruptIn incMinuteButton(PB_5);  
extern int alarmMinute;
int alarmHour = 0;
int alarmMinute = 0;
bool alarmSet = false;
PwmOut speaker(D9);









int main()
{
    while (true) {

        Alarm alarm(lcd);

     alarm.setAlarmTime(7, 30);
     alarm.toggleAlarmEnabled();
     alarm.snooze();
     alarm.mute();
     alarm.checkAlarm();
     alarm.updateDisplay();


        printf("Test\n");
        ThisThread::sleep_for(1s);


    }


    /*
    setButton.rise(&setAlarm);
    incHourButton.rise(&incrementHour);
    incMinuteButton.rise(&incrementMinute);

     alarmTicker.attach(&checkAlarm, 60.0);
    */
     

}



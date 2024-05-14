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

float latitude;
float longditude;









int main()
{
    do {

        
        json jsonData = GetInitialInformation();

        // set lat and logn from Geolocation
        latitude = jsonData["lat"];
        longditude = jsonData["long"];

        lcd.init();
        lcd.display();
        lcd.printf("test");


        Alarm alarm(lcd);
        alarm.setAlarmTime(4, 10);
        


        printf("Test\n");
        ThisThread::sleep_for(1s);


    } while(false);


    /*
    setButton.rise(&setAlarm);
    incHourButton.rise(&incrementHour);
    incMinuteButton.rise(&incrementMinute);

     alarmTicker.attach(&checkAlarm, 60.0);
    */
     

}



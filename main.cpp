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
extern int alarmHour;
extern int alarmMinute;
extern bool alarmSet;

PwmOut speaker(D9);




float latitude;
float longditude;









int main()
{
    do {

        lcd.init();
        lcd.display();
        lcd.printf("test");

        int test = 2;


        //test ingenting
        if (test == 0){
            return 0;
        }

        //test sondre
        if (test == 1){
            json jsonData = GetInitialInformation();


            //set lat and logn from Geolocation
            cout << jsonData.dump() << endl;
            //latitude = jsonData["lat"].get(int);
            //longditude = jsonData["long"];


            cout << jsonData["DATE"] << endl;
        }

        //test arne
        if (test == 2) {
        Alarm alarm(&speaker);

        // Simulate setting the alarm time to 07:30
        alarm.setAlarm(7, 30);

        // Simulate enabling the alarm
        alarm.enableAlarm();

        // Update display to show the set alarm
        alarm.updateDisplay();

        // Keep the system running to respond to button presses
        while (true) {
            ThisThread::sleep_for(1s); // Sleep to save CPU resources
        }
    }


        //test knut
        if (test == 3){
            json jsonData = GetEntireNewsFeed();

        }

        //test henrik
        if (test == 4){

        }

        //test martin
        if (test == 5){

        }





        //printf("Test\n");
        ThisThread::sleep_for(1s);


    } while(false);


    /*
    setButton.rise(&setAlarm);
    incHourButton.rise(&incrementHour);
    incMinuteButton.rise(&incrementMinute);

     alarmTicker.attach(&checkAlarm, 60.0);
    */
     

}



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
#include "startup.h"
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

        int test = 1;


        //test ingenting
        if (test == 0){
            return 0;
        }

        //test sondre
        if (test == 1){


            getUNIXTime();


            /*
            json jsonData = GetInitialInformation();


            //set lat and logn from Geolocation
            cout << jsonData.dump() << endl;
            //latitude = jsonData["lat"].get(int);
            //longditude = jsonData["long"];


            cout << jsonData["DATE"] << endl;
            */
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
            printf("Starting system...\n");
            lcd.init();  // Initialize the LCD
            lcd.display();  // Turn on the LCD display
            lcd.clear();  // Clear any pre-existing data on the display

            updateTimeWithFetchedData();  // Update system time from IP-API

            while (true) {
                time_t now = time(NULL);  // Get the current time
                struct tm *now_tm = localtime(&now);  // Convert time_t to tm struct

                char buffer[32];  // Buffer to hold the time string
                strftime(buffer, sizeof(buffer), "%a %d %b %H:%M", now_tm);  // Format the time e.g., "Fri 14 Apr 14:01"

                lcd.setCursor(0, 0);  // Set cursor at the beginning of the first line
                lcd.printf("%s", buffer);  // Display the formatted time on the LCD

                ThisThread::sleep_for(1000ms);  // Wait for one minute

            }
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



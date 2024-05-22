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

PwmOut speaker(D0);


// Init functions
void setbuttonUP();
void setbuttonDOWN();
void setbuttonLEFT();
void setbuttonRIGHT();
void setbuttonSWAP();



//set up the interupt buttons
InterruptIn upButton(D1, PullDown);  
InterruptIn downButton(D2, PullDown);  
InterruptIn leftButton(D4, PullDown); 
InterruptIn rightButton(D5, PullDown);
//swap screen button
InterruptIn screenButton(BUTTON1, PullUp);      //needs to be pullup for god knows why.

volatile bool buttonUP;
volatile bool buttonDOWN;
volatile bool buttonLEFT;
volatile bool buttonRIGHT;
volatile bool buttonSWAP;





int unix;               //working
char unixString[15];    //working
float latitude;         //semi, to float not 100%
float longditude;       //semi, to float not 100%
char city[100];         //wokring

Alarm *alarm;  // Global pointer to Alarm object

void setbuttonUP() {
    buttonUP = true;
    alarm->buttonUP = true;  // Update the flag in the Alarm object
}
void setbuttonDOWN() {
    buttonDOWN = true;
    alarm->buttonDOWN = true;  // Update the flag in the Alarm object
}
void setbuttonLEFT() {
    buttonLEFT = true;
    alarm->buttonLEFT = true;  // Update the flag in the Alarm object
}
void setbuttonRIGHT() {
    buttonRIGHT = true;
    alarm->buttonRIGHT = true;  // Update the flag in the Alarm object
}
void setbuttonSWAP() {
    buttonSWAP = true;
}

    enum Screen {
        BOOT_SCREEN,
        CLOCK_SCREEN,
        ALARM_SCREEN,
        TEMPHUM_SCREEN,
        WEATHER_SCREEN,
        CITY_INPUT_SCREEN,
        NEWSFEED_SCREEN
    } screen;



int main()
{
    bool loop = false;
    int test = 2;


    
    upButton.rise(&setbuttonUP);
    downButton.rise(&setbuttonDOWN);
    leftButton.rise(&setbuttonLEFT);
    rightButton.rise(&setbuttonRIGHT);
    screenButton.fall(&setbuttonSWAP);


    do {

        lcd.init();
        lcd.display();
        lcd.printf("test");

        NetworkInterface *network = getWIFI();



        //Vanlig Main
        if (test == 0){

            json jsonData = GetInitialInformation(network);



            //set lat and logn from Geolocation
            if (jsonData["lat"].is_number_float()) {
            latitude = jsonData["lat"];
            }
            else {
            printf("ERROR READING LATITUDE AS A FLOAT");
            }


            longditude = jsonData["lon"];

            //get the city as a string out from the json then into a char buffer
            string cityStr = jsonData["city"];  // Extract the std::string from the JSON data

            // Ensure the string is not longer than the char array
            if (cityStr.length() < sizeof(city)) {
                strcpy(city, cityStr.c_str());  // Copy the content to the char array
            }
            else {
                // Trunkate the city name. (realistically we can't display more than 15 characters anyway. might add a strolling loop on longer names)
                cityStr.copy(city, sizeof(city) - 1);  // Copy up to the size of the array
                city[sizeof(city) - 1] = '\0';  // Ensure null-termination
            }

            //get unix time
            unix = getUNIXTime(network);
            //int to string
            sprintf(unixString, "%d", unix);



            //reset display and print unix time
            lcd.home();
            lcd.printf("UNIX TIME");
            lcd.setCursor(0, 1);

            if (unix == 0){
                printf("Error getting unix time");
                lcd.printf("ERROR");
            }
            lcd.printf(unixString);
            ThisThread::sleep_for(2s);

            //restet display and print coords
            lcd.clear();
            lcd.home();

            lcd.printf("Lat : %d", latitude);
            lcd.setCursor(0, 1);
            lcd.printf("Long: %d", longditude);
            ThisThread::sleep_for(10s);


            //reset the display and display the city
            lcd.clear();
            lcd.home();
            
            lcd.printf("City:");
            lcd.setCursor(0, 1);
            lcd.printf(city);
            

            ThisThread::sleep_for(2s);


            return 0;
        }

        //test sondre
        if (test == 1){
            while (true) {
                if (buttonUP) {
                buttonUP = false;
                printf("buttonUP\n");
                }
                if (buttonDOWN) {
                buttonDOWN = false;
                printf("buttonDOWN\n");
                }
                if (buttonLEFT) {
                buttonLEFT = false;
                printf("buttonLEFT\n");
                }
                if (buttonRIGHT) {
                buttonRIGHT = false;
                printf("buttonRIGHT\n");
                }
                if (buttonSWAP) {
                buttonSWAP = false;
                printf("buttonSWAP\n");
                }
            }
        }

        //test arne
         if (test == 2) {
            Alarm alarmObject(&speaker, lcd);
            alarm = &alarmObject;

            // Simulate setting the alarm time to 07:30
            alarm->setAlarm(7, 30);

            // Simulate enabling the alarm
            alarm->enableAlarm();

            // Update display to show the set alarm
            alarm->updateDisplay();

            // Keep the system running to respond to button presses
            while (true) {
                alarm->handleButtonPresses();
                ThisThread::sleep_for(1s); // Sleep to save CPU resources
            }
        }

        //test knut
        if (test == 3){
            json jsonData = getNewsFeed(network);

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

            getUNIXTime(network);  // Update system time from IP-API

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
        //ThisThread::sleep_for(1s);


    } while(loop);


    /*
    setButton.rise(&setAlarm);
    incHourButton.rise(&incrementHour);
    incMinuteButton.rise(&incrementMinute);

     alarmTicker.attach(&checkAlarm, 60.0);
    */
     

}


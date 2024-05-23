
/* 

    * @file startup.cpp
    * @author SondreKK

 */
 
#include "clock.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include <ctime>



void basicClock(DFRobot_RGBLCD1602 &lcd){
            printf("Starting system...\n");

            while (true) {
                time_t now = time(NULL);  // Get the current time
                struct tm *now_tm = localtime(&now);  // Convert time_t to tm struct

                char buffer[32];  // Buffer to hold the time string
                strftime(buffer, sizeof(buffer), "%a %d %b %H:%M", now_tm);  // Format the time e.g., "Fri 14 Apr 14:01"

                lcd.clear();
                lcd.home();
                lcd.printf("%s", buffer);  // Display the formatted time on the LCD

                ThisThread::sleep_for(15s);  // Regulary update the screen

            }
}
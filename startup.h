/* 

    * @file startup.h
    * @author SondreKK

 */
 
#ifndef STARTUP_H
#define STARTUP_H


#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"
#include <string>


int getUNIXTime(NetworkInterface *network, int offset);

int getUNIXoffset(string offsetString);

NetworkInterface* getWIFI();

void startupScreen(DFRobot_RGBLCD1602& lcd, float lat, float lon, char city[100], int unix);

#endif

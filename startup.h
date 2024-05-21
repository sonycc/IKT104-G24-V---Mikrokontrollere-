/* 

    * @file startup.h
    * @author SondreKK

 */
 
#ifndef STARTUP_H
#define STARTUP_H


#include "mbed.h"

int getUNIXTime(NetworkInterface *network);

NetworkInterface* getWIFI();

#endif

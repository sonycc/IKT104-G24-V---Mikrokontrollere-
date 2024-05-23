
/* 

    * @file startup.cpp
    * @author SondreKK

 */
 
#ifndef CLOCK_H
#define CLOCK_H

#include "json.hpp"
#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"


using json = nlohmann::json;

json GetInfo();
void updateTimeWithFetchedData();
void basicClock(DFRobot_RGBLCD1602 &lcd);

#endif 
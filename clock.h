
/* 

    * @file startup.cpp
    * @author SondreKK

 */
 
#ifndef CLOCK_H
#define CLOCK_H

#include "json.hpp"
#include "mbed.h"

using json = nlohmann::json;

json GetInfo();
void updateTimeWithFetchedData();

#endif 
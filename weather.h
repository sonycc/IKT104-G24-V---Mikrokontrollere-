// geolocation.h
#ifndef WEATHER_H
#define WEATHER_H

#include "DFRobot_RGBLCD1602.h"
#include <string> 


std::string getWeather(float latitude, float longditude);
void displayWeather(DFRobot_RGBLCD1602& lcd, std::string weatherMessage);

#endif

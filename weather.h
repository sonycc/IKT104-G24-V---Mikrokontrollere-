// geolocation.h
#ifndef WEATHER_H
#define WEATHER_H

#include "DFRobot_RGBLCD1602.h"
#include <string> 


std::string getWeather(float latitude = 58.3405, float longditude = 8.59343);
void displayWeather(DFRobot_RGBLCD1602& lcd, std::string weatherMessage);

#endif

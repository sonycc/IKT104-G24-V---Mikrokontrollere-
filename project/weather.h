// weather.h
#ifndef WEATHER_H
#define WEATHER_H

#include "DFRobot_RGBLCD1602.h"
#include "json.hpp"
#include "mbed.h"
#include <iostream>
#include <cstdio>
#include <ostream>
#include "helperFuncs.h"

using json = nlohmann::json;


nlohmann::json getWeatherGPS(NetworkInterface *network, float lat, float lon);
nlohmann::json getWeatherCity(NetworkInterface *network, char city[100]);

json getCoordsFromLocation(NetworkInterface *network, char city[100]);



void displayWeather(DFRobot_RGBLCD1602& lcd, nlohmann::json weatherData);
void updateWeather(DFRobot_RGBLCD1602& lcd, NetworkInterface *network, float lat, float lon);

#endif

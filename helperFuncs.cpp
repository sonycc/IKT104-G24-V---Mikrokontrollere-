/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file helperFuncs.H
    * @author SondreKK

 */

#include "helperFuncs.h"
#include <string>


//define default screen to boot
Screen screen = CLOCK_SCREEN;


//output enum value
const char* screenToString(Screen screen) {
    switch(screen) {
        case CLOCK_SCREEN:
            return "CLOCK_SCREEN";
        case ALARM_SCREEN:
            return "ALARM_SCREEN";
        case TEMPHUM_SCREEN:     
            return "TEMPHUM_SCREEN";
        case WEATHER_SCREEN:
            return "WEATHER_SCREEN";
        case CITY_INPUT_SCREEN:
            return "CITY_INPUT_SCREEN";
        case NEWSFEED_SCREEN: 
            return "NEWSFEED_SCREEN";
        default:
            return "UNKNOWN_SCREEN";
    }
}




std::string weatherConditionToString(std::string condition) {
    if (condition == "clearsky_day") {
        return "Clear Sky Day";
    } else if (condition == "clearsky_night") {
        return "Clear Sky Night";
    } else if (condition == "clearsky_polartwilight") {
        return "Clear Sky, Polar Twilight";
    } else if (condition == "fair_day") {
        return "Fair Day";
    } else if (condition == "fair_night") {
        return "Fair Night";
    } else if (condition == "fair_polartwilight") {
        return "Fair, Polar Twilight";
    } else if (condition == "lightssnowshowersandthunder_day") {
        return "Light Snow Showers and Thunder Day";
    } else if (condition == "lightssnowshowersandthunder_night") {
        return "Light Snow Showers and Thunder Night";
    } else if (condition == "lightssnowshowersandthunder_polartwilight") {
        return "Light Snow Showers and Thunder, Polar Twilight";
    } else if (condition == "lightsnowshowers_day") {
        return "Light Snow Showers Day";
    } else if (condition == "lightsnowshowers_night") {
        return "Light Snow Showers Night";
    } else if (condition == "lightsnowshowers_polartwilight") {
        return "Light Snow Showers, Polar Twilight";
    } else if (condition == "heavyrainandthunder") {
        return "Heavy Rain and Thunder";
    } else if (condition == "heavysnowandthunder") {
        return "Heavy Snow and Thunder";
    } else if (condition == "rainandthunder") {
        return "Rain and Thunder";
    } else if (condition == "heavysleetshowersandthunder_day") {
        return "Heavy Sleet Showers and Thunder Day";
    } else if (condition == "heavysleetshowersandthunder_night") {
        return "Heavy Sleet Showers and Thunder Night";
    } else if (condition == "heavysleetshowersandthunder_polartwilight") {
        return "Heavy Sleet Showers and Thunder, Polar Twilight";
    } else if (condition == "heavysnow") {
        return "Heavy Snow";
    } else if (condition == "heavyrainshowers_day") {
        return "Heavy Rain Showers Day";
    } else if (condition == "heavyrainshowers_night") {
        return "Heavy Rain Showers Night";
    } else if (condition == "heavyrainshowers_polartwilight") {
        return "Heavy Rain Showers, Polar Twilight";
    } else if (condition == "lightsleet") {
        return "Light Sleet";
    } else if (condition == "heavyrain") {
        return "Heavy Rain";
    } else if (condition == "lightrainshowers_day") {
        return "Light Rain Showers Day";
    } else if (condition == "lightrainshowers_night") {
        return "Light Rain Showers Night";
    } else if (condition == "lightrainshowers_polartwilight") {
        return "Light Rain Showers, Polar Twilight";
    } else if (condition == "heavysleetshowers_day") {
        return "Heavy Sleet Showers Day";
    } else if (condition == "heavysleetshowers_night") {
        return "Heavy Sleet Showers Night";
    } else if (condition == "heavysleetshowers_polartwilight") {
        return "Heavy Sleet Showers, Polar Twilight";
    } else if (condition == "lightsleetshowers_day") {
        return "Light Sleet Showers Day";
    } else if (condition == "lightsleetshowers_night") {
        return "Light Sleet Showers Night";
    } else if (condition == "lightsleetshowers_polartwilight") {
        return "Light Sleet Showers, Polar Twilight";
    } else if (condition == "snow") {
        return "Snow";
    } else if (condition == "heavyrainshowersandthunder_day") {
        return "Heavy Rain Showers and Thunder Day";
    } else if (condition == "heavyrainshowersandthunder_night") {
        return "Heavy Rain Showers and Thunder Night";
    } else if (condition == "heavyrainshowersandthunder_polartwilight") {
        return "Heavy Rain Showers and Thunder, Polar Twilight";
    } else if (condition == "snowshowers_day") {
        return "Snow Showers Day";
    } else if (condition == "snowshowers_night") {
        return "Snow Showers Night";
    } else if (condition == "snowshowers_polartwilight") {
        return "Snow Showers, Polar Twilight";
    } else if (condition == "fog") {
        return "Fog";
    } else if (condition == "snowshowersandthunder_day") {
        return "Snow Showers and Thunder Day";
    } else if (condition == "snowshowersandthunder_night") {
        return "Snow Showers and Thunder Night";
    } else if (condition == "snowshowersandthunder_polartwilight") {
        return "Snow Showers and Thunder, Polar Twilight";
    } else if (condition == "lightssnowandthunder") {
        return "Light Snow and Thunder";
    } else if (condition == "heavysleetandthunder") {
        return "Heavy Sleet and Thunder";
    } else if (condition == "lightrain") {
        return "Light Rain";
    } else if (condition == "rainshowersandthunder_day") {
        return "Rain Showers and Thunder Day";
    } else if (condition == "rainshowersandthunder_night") {
        return "Rain Showers and Thunder Night";
    } else if (condition == "rainshowersandthunder_polartwilight") {
        return "Rain Showers and Thunder, Polar Twilight";
    } else if (condition == "rain") {
        return "Rain";
    } else if (condition == "lightsnow") {
        return "Light Snow";
    } else if (condition == "lightrainshowersandthunder_day") {
        return "Light Rain Showers and Thunder Day";
    } else if (condition == "lightrainshowersandthunder_night") {
        return "Light Rain Showers and Thunder Night";
    } else if (condition == "lightrainshowersandthunder_polartwilight") {
        return "Light Rain Showers and Thunder, Polar Twilight";
    } else if (condition == "heavysleet") {
        return "Heavy Sleet";
    } else if (condition == "sleetandthunder") {
        return "Sleet and Thunder";
    } else if (condition == "lightrainandthunder") {
        return "Light Rain and Thunder";
    } else if (condition == "sleet") {
        return "Sleet";
    } else if (condition == "lightssleetshowersandthunder_day") {
        return "Light Sleet Showers and Thunder Day";
    } else if (condition == "lightssleetshowersandthunder_night") {
        return "Light Sleet Showers and Thunder Night";
    } else if (condition == "lightssleetshowersandthunder_polartwilight") {
        return "Light Sleet Showers and Thunder, Polar Twilight";
    } else if (condition == "lightsleetandthunder") {
        return "Light Sleet and Thunder";
    } else if (condition == "partlycloudy_day") {
        return "Partly Cloudy Day";
    } else if (condition == "partlycloudy_night") {
        return "Partly Cloudy Night";
    } else if (condition == "partlycloudy_polartwilight") {
        return "Partly Cloudy, Polar Twilight";
    } else if (condition == "sleetshowersandthunder_day") {
        return "Sleet Showers and Thunder Day";
    } else if (condition == "sleetshowersandthunder_night") {
        return "Sleet Showers and Thunder Night";
    } else if (condition == "sleetshowersandthunder_polartwilight") {
        return "Sleet Showers and Thunder, Polar Twilight";
    } else if (condition == "rainshowers_day") {
        return "Rain Showers Day";
    } else if (condition == "rainshowers_night") {
        return "Rain Showers Night";
    } else if (condition == "rainshowers_polartwilight") {
        return "Rain Showers, Polar Twilight";
    } else if (condition == "snowandthunder") {
        return "Snow and Thunder";
    } else if (condition == "sleetshowers_day") {
        return "Sleet Showers Day";
    } else if (condition == "sleetshowers_night") {
        return "Sleet Showers Night";
    } else if (condition == "sleetshowers_polartwilight") {
        return "Sleet Showers, Polar Twilight";
    } else if (condition == "cloudy") {
        return "Cloudy";
    } else if (condition == "heavysnowshowersandthunder_day") {
        return "Heavy Snow Showers and Thunder Day";
    } else if (condition == "heavysnowshowersandthunder_night") {
        return "Heavy Snow Showers and Thunder Night";
    } else if (condition == "heavysnowshowersandthunder_polartwilight") {
        return "Heavy Snow Showers and Thunder, Polar Twilight";
    } else if (condition == "heavysnowshowers_day") {
        return "Heavy Snow Showers Day";
    } else if (condition == "heavysnowshowers_night") {
        return "Heavy Snow Showers Night";
    } else if (condition == "heavysnowshowers_polartwilight") {
        return "Heavy Snow Showers, Polar Twilight";
    } else {
        return "Unknown Condition";
    }
}

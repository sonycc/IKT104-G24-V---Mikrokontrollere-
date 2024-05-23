/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0


    * @file helperFuncs.H
    * @author SondreKK

 */

#include "helperFuncs.h"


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



//enum that can come from the weather API
typedef enum {
        clearsky_day,
        clearsky_night,
        clearsky_polartwilight,
        fair_day,
        fair_night,
        fair_polartwilight,
        lightssnowshowersandthunder_day,
        lightssnowshowersandthunder_night,
        lightssnowshowersandthunder_polartwilight,
        lightsnowshowers_day,
        lightsnowshowers_night,
        lightsnowshowers_polartwilight,
        heavyrainandthunder,
        heavysnowandthunder,
        rainandthunder,
        heavysleetshowersandthunder_day,
        heavysleetshowersandthunder_night,
        heavysleetshowersandthunder_polartwilight,
        heavysnow,
        heavyrainshowers_day,
        heavyrainshowers_night,
        heavyrainshowers_polartwilight,
        lightsleet,
        heavyrain,
        lightrainshowers_day,
        lightrainshowers_night,
        lightrainshowers_polartwilight,
        heavysleetshowers_day,
        heavysleetshowers_night,
        heavysleetshowers_polartwilight,
        lightsleetshowers_day,
        lightsleetshowers_night,
        lightsleetshowers_polartwilight,
        snow,
        heavyrainshowersandthunder_day,
        heavyrainshowersandthunder_night,
        heavyrainshowersandthunder_polartwilight,
        snowshowers_day,
        snowshowers_night,
        snowshowers_polartwilight,
        fog,
        snowshowersandthunder_day,
        snowshowersandthunder_night,
        snowshowersandthunder_polartwilight,
        lightsnowandthunder,
        heavysleetandthunder,
        lightrain,
        rainshowersandthunder_day,
        rainshowersandthunder_night,
        rainshowersandthunder_polartwilight,
        rain,
        lightsnow,
        lightrainshowersandthunder_day,
        lightrainshowersandthunder_night,
        lightrainshowersandthunder_polartwilight,
        heavysleet,
        sleetandthunder,
        lightrainandthunder,
        sleet,
        lightssleetshowersandthunder_day,
        lightssleetshowersandthunder_night,
        lightssleetshowersandthunder_polartwilight,
        lightsleetandthunder,
        partlycloudy_day,
        partlycloudy_night,
        partlycloudy_polartwilight,
        sleetshowersandthunder_day,
        sleetshowersandthunder_night,
        sleetshowersandthunder_polartwilight,
        rainshowers_day,
        rainshowers_night,
        rainshowers_polartwilight,
        snowandthunder,
        sleetshowers_day,
        sleetshowers_night,
        sleetshowers_polartwilight,
        cloudy,
        heavysnowshowersandthunder_day,
        heavysnowshowersandthunder_night,
        heavysnowshowersandthunder_polartwilight,
        heavysnowshowers_day,
        heavysnowshowers_night,
        heavysnowshowers_polartwilight
      } WeatherCondition;


      const char* weatherConditionToString(WeatherCondition condition) {
    switch(condition) {
        case clearsky_day:
            return "Clear Sky Day";
        case clearsky_night:
            return "Clear Sky Night";
        case clearsky_polartwilight:
            return "Clear Sky, Polar Twilight";
        case fair_day:
            return "Fair Day";
        case fair_night:
            return "Fair Night";
        case fair_polartwilight:
            return "Fair, Polar Twilight";
        case lightssnowshowersandthunder_day:
            return "Light Snow Showers and Thunder Day";
        case lightssnowshowersandthunder_night:
            return "Light Snow Showers and Thunder Night";
        case lightssnowshowersandthunder_polartwilight:
            return "Light Snow Showers and Thunder, Polar Twilight";
        case lightsnowshowers_day:
            return "Light Snow Showers Day";
        case lightsnowshowers_night:
            return "Light Snow Showers Night";
        case lightsnowshowers_polartwilight:
            return "Light Snow Showers, Polar Twilight";
        case heavyrainandthunder:
            return "Heavy Rain and Thunder";
        case heavysnowandthunder:
            return "Heavy Snow and Thunder";
        case rainandthunder:
            return "Rain and Thunder";
        case heavysleetshowersandthunder_day:
            return "Heavy Sleet Showers and Thunder Day";
        case heavysleetshowersandthunder_night:
            return "Heavy Sleet Showers and Thunder Night";
        case heavysleetshowersandthunder_polartwilight:
            return "Heavy Sleet Showers and Thunder, Polar Twilight";
        case heavysnow:
            return "Heavy Snow";
        case heavyrainshowers_day:
            return "Heavy Rain Showers Day";
        case heavyrainshowers_night:
            return "Heavy Rain Showers Night";
        case heavyrainshowers_polartwilight:
            return "Heavy Rain Showers, Polar Twilight";
        case lightsleet:
            return "Light Sleet";
        case heavyrain:
            return "Heavy Rain";
        case lightrainshowers_day:
            return "Light Rain Showers Day";
        case lightrainshowers_night:
            return "Light Rain Showers Night";
        case lightrainshowers_polartwilight:
            return "Light Rain Showers, Polar Twilight";
        case heavysleetshowers_day:
            return "Heavy Sleet Showers Day";
        case heavysleetshowers_night:
            return "Heavy Sleet Showers Night";
        case heavysleetshowers_polartwilight:
            return "Heavy Sleet Showers, Polar Twilight";
        case lightsleetshowers_day:
            return "Light Sleet Showers Day";
        case lightsleetshowers_night:
            return "Light Sleet Showers Night";
        case lightsleetshowers_polartwilight:
            return "Light Sleet Showers, Polar Twilight";
        case snow:
            return "Snow";
        case heavyrainshowersandthunder_day:
            return "Heavy Rain Showers and Thunder Day";
        case heavyrainshowersandthunder_night:
            return "Heavy Rain Showers and Thunder Night";
        case heavyrainshowersandthunder_polartwilight:
            return "Heavy Rain Showers and Thunder, Polar Twilight";
        case snowshowers_day:
            return "Snow Showers Day";
        case snowshowers_night:
            return "Snow Showers Night";
        case snowshowers_polartwilight:
            return "Snow Showers, Polar Twilight";
        case fog:
            return "Fog";
        case snowshowersandthunder_day:
            return "Snow Showers and Thunder Day";
        case snowshowersandthunder_night:
            return "Snow Showers and Thunder Night";
        case snowshowersandthunder_polartwilight:
            return "Snow Showers and Thunder, Polar Twilight";
        case lightsnowandthunder:
            return "Light Snow and Thunder";
        case heavysleetandthunder:
            return "Heavy Sleet and Thunder";
        case lightrain:
            return "Light Rain";
        case rainshowersandthunder_day:
            return "Rain Showers and Thunder Day";
        case rainshowersandthunder_night:
            return "Rain Showers and Thunder Night";
        case rainshowersandthunder_polartwilight:
            return "Rain Showers and Thunder, Polar Twilight";
        case rain:
            return "Rain";
        case lightsnow:
            return "Light Snow";
        case lightrainshowersandthunder_day:
            return "Light Rain Showers and Thunder Day";
        case lightrainshowersandthunder_night:
            return "Light Rain Showers and Thunder Night";
        case lightrainshowersandthunder_polartwilight:
            return "Light Rain Showers and Thunder, Polar Twilight";
        case heavysleet:
            return "Heavy Sleet";
        case sleetandthunder:
            return "Sleet and Thunder";
        case lightrainandthunder:
            return "Light Rain and Thunder";
        case sleet:
            return "Sleet";
        case lightssleetshowersandthunder_day:
            return "Light Sleet Showers and Thunder Day";
        case lightssleetshowersandthunder_night:
            return "Light Sleet Showers and Thunder Night";
        case lightssleetshowersandthunder_polartwilight:
            return "Light Sleet Showers and Thunder, Polar Twilight";
        case lightsleetandthunder:
            return "Light Sleet and Thunder";
        case partlycloudy_day:
            return "Partly Cloudy Day";
        case partlycloudy_night:
            return "Partly Cloudy Night";
        case partlycloudy_polartwilight:
            return "Partly Cloudy, Polar Twilight";
        case sleetshowersandthunder_day:
            return "Sleet Showers and Thunder Day";
        case sleetshowersandthunder_night:
            return "Sleet Showers and Thunder Night";
        case sleetshowersandthunder_polartwilight:
            return "Sleet Showers and Thunder, Polar Twilight";
        case rainshowers_day:
            return "Rain Showers Day";
        case rainshowers_night:
            return "Rain Showers Night";
        case rainshowers_polartwilight:
            return "Rain Showers, Polar Twilight";
        case snowandthunder:
            return "Snow and Thunder";
        case sleetshowers_day:
            return "Sleet Showers Day";
        case sleetshowers_night:
            return "Sleet Showers Night";
        case sleetshowers_polartwilight:
            return "Sleet Showers, Polar Twilight";
        case cloudy:
            return "Cloudy";
        case heavysnowshowersandthunder_day:
            return "Heavy Snow Showers and Thunder Day";
        case heavysnowshowersandthunder_night:
            return "Heavy Snow Showers and Thunder Night";
        case heavysnowshowersandthunder_polartwilight:
            return "Heavy Snow Showers and Thunder, Polar Twilight";
        case heavysnowshowers_day:
            return "Heavy Snow Showers Day";
        case heavysnowshowers_night:
            return "Heavy Snow Showers Night";
        case heavysnowshowers_polartwilight:
            return "Heavy Snow Showers, Polar Twilight";
        default:
            return "Unknown Condition";
    }
}

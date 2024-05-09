// weather.cpp

#include <iostream>


void weather(){

    Ticker timer;
timer.attach(&get_weather_data, 900); // 900 seconds = 15 minutes


    //http://ip-api.com/json/
    printf("got Weather\n");
}


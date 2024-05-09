
/* 

    * @file startup.cpp
    * @author SondreKK

 */
 
#include <ctime>
#include <iostream>
#include "mbed.h"

//Kopied from https://os.mbed.com/docs/mbed-os/v6.16/apis/time.html
void time(){
    

    while (true) {
        time_t seconds = time(NULL);

        printf("Time as seconds since January 1, 1970 = %u\n", (unsigned int)seconds);

        printf("Time as a basic string = %s", ctime(&seconds));

        char buffer[32];
        strftime(buffer, 32, "%I:%M %p\n", localtime(&seconds));
        printf("Time as a custom formatted string = %s", buffer);

        ThisThread::sleep_for(1s);
    }

}

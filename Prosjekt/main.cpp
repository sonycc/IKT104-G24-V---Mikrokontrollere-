/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mbed.h"
#include <cstdio>
//ip
//json
//rgb display

#include "geolocation.h"
#include "alarm.h"











int main()
{
    while (true) {
        IPGeolocation();
        printf("Test\n");
        ThisThread::sleep_for(1s);
    }
}






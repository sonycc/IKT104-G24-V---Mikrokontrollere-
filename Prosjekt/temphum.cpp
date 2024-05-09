#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"
#include "HTS221Sensor.h"
#include <cstdio>

#define WAIT_TIME_MS 1000

void tempHum() {

    I2C lcdI2C(D14, D15);
    DevI2C i2c(PB_11, PB_10);


    DFRobot_RGBLCD1602 lcd(&lcdI2C, RGB_ADDRESS_V10_7BIT);

    HTS221Sensor hts221(&i2c);

    bool displayHumidity = false;

    lcd.init(); 
    lcd.display(); 
    lcd.clear(); 

    if (hts221.init(NULL) != 0){
    lcd.printf ("failed to initialize HTS221 device");
    }

    if (hts221.enable() != 0){
        lcd.printf ("failed to enable HTS221 device");
    }


    while (true) {


        float hum;
        float temp;

            lcd.clear();

            lcd.printf("Temp: ");

            hts221.get_temperature(&temp);

            lcd.printf ("%.1f C", temp);

            lcd.setCursor(0, 1);

            lcd.printf("Humidity: ");

            hts221.get_humidity(&hum);

            lcd.printf ("%.1f %%", hum);

        
        thread_sleep_for(WAIT_TIME_MS);

    }

}
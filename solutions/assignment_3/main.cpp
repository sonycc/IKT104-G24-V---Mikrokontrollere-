#include "mbed.h"
#include <cstdio>
#include <string>

#include "DFRobot_RGBLCD1602.h"
#include "HTS221Sensor.h"


DigitalIn   buttonpin(D1); // Button Pin
DigitalOut myled(LED1); //onborad LED for debugging
DigitalOut buttonled(LED2); //onborad LED for debugging

DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts221(&i2c);

    float hum;
    float temp;
    bool temp_hum;



int main(void)
{
    temp_hum = false;

    I2C lcdI2C(D14, D15); 
    DFRobot_RGBLCD1602 lcd(&lcdI2C); // Note: If you are using display V1.0, you will need to add RGB_ADDRESS_V10_7BIT as second parameter
    lcd.init(); lcd.display(); lcd.printf("Hello World!");


  // Init HTS221 with default params (NULL)
  if (hts221.init(NULL) != 0) {
    printf("Failed to initialize HTS221 device!\n");
  }

  // Power up the HTS221 device
  if (hts221.enable() != 0) {
    printf("Failed to power up HTS221 device!\n");
  }





    while (true) {

        hts221.get_humidity(&hum);
        hts221.get_temperature(&temp);
        printf("Humidity: %.1f %% | Temperature: %.1f C\n", hum, temp);

        if (buttonpin == 1) {
            if (temp_hum) {
            temp_hum = false;
            buttonled = 0;
            }
            else {
            temp_hum = true;
            buttonled = 1;
            }
        thread_sleep_until(200); //give the button time to registrer
        }

    if (temp_hum) {

    lcd.clear();
    lcd.printf("Humidity: %.1f %%", hum);
    

    lcd.setRGB(255*(100.0-hum)/100, 255*(100.0-hum)/100, 255);
    // white    255 255 255
    // blue     0   0   255
    }
    else {

    lcd.clear();
    lcd.printf("Temp: %.1f C", temp);

    if (temp < 20) {
    lcd.setRGB(0, 0, 255); //set blue on "cold"
    }else if (temp <= 24) {
    lcd.setRGB(255, 160, 0); //set orange on "medium"
    }else {
    lcd.setRGB(255, 0, 0); //set red on "hot"
    }

    }
    thread_sleep_for(1000); // check the value every second
  }
}

#include "mbed.h"
#include <cstdio>
#include <string>

#include "DFRobot_RGBLCD.cpp"




DigitalIn   buttonpin(D3); // Button Pin

AnalogIn    ain(A5); // Potentiometer Pin

PwmOut      led1(D0); // Led1 Pin
PwmOut      led2(D1); // Led2 Pin
PwmOut      led3(D2); // Led3 Pin



DigitalOut myled(LED1); //onborad LED for debugging
DigitalOut buttonled(LED2); //onborad LED for debugging





int main(void)
{

    led1.period_ms(10);
    led2.period_ms(10);
    led3.period_ms(10);

    float led1_value = 0;
    float led2_value = 0;
    float led3_value = 0;


    while (1) {

        // value to check for in the potentiometer
        float potato = 0.3f;
        
        if (ain > potato) {
            myled = 1;
        } else {
            myled = 0;
        }

        //check if the board detects the button
        buttonled = buttonpin;


        if (buttonpin == 0){

            // PWM math, (better ways to do this and this is not perfect, there are overlaps between led1 100% and led2 0%)
            led1_value = ((ain.read())  -0.01)  *3;
            led2_value = ((ain.read())  -0.33)  *3;
            led3_value = ((ain.read())  -0.66)  *3;

            //floor and ceil capping
            if (led1_value > 1.0f){
                led1_value = 1.0f;
            }
            if (led2_value > 1.0f){
                led2_value = 1.0f;
            }
            if (led3_value > 1.0f){
                led3_value = 1.0f;
            }

            if (led1_value < 0.0f){
                led1_value = 0.0f;
            }
            if (led2_value < 0.0f){
                led2_value = 0.0f;
            }
            if (led3_value < 0.0f){
                led3_value = 0.0f;
            }

            //set the output
            led1.write(led1_value);
            led2.write(led2_value);
            led3.write(led3_value);

            //check 10 times a sec so sleep. Could also do this async in a different thread.
            ThisThread::sleep_for(200ms);
        }

        // output full brightnes
        else if (buttonpin == 1) {
        led1.write(1.0f);
        led2.write(1.0f);
        led3.write(1.0f);
        }
        
        





        // print the percentage values (9600 BAUD).
        printf("percentage: %3.3f %3.3f %3.3f \n", led1_value, led2_value, led3_value);




        //sleep 10 times a second
        ThisThread::sleep_for(200ms);
    }
}


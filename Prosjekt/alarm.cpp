/**
 * @file alarm.cpp
 * @author Arne August Dalene
 */
#include "mbed.h"
#include <cstdio>
#include "geolocation.h"
#include "alarm.h"

//oppgave3

void soundAlarm() {
    
    speaker.period(1.0 / 440);
    speaker = 0.5;  

    
    ThisThread::sleep_for(600000); 
    speaker = 0;  
    lcd.locate(0,1);
    lcd.printf("                ");  
}

void checkAlarm() {

    time_t seconds = time(NULL);
    struct tm *timeInfo = localtime(&seconds);

    
    if (timeInfo->tm_hour == alarmHour && timeInfo->tm_min == alarmMinute) {
        soundAlarm();
        lcd.locate(0,1);
        lcd.printf("Alarm (A) %02d:%02d", alarmHour, alarmMinute);
    }
}
//oppgave4
void setAlarm() {
    alarmSet = !alarmSet;
    if (alarmSet) {

        lcd.locate(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.locate(0,1);
        lcd.printf("                ");
    }
}

void incrementHour() {
    alarmHour = (alarmHour + 1) % 24;
    if (alarmSet) {
        lcd.locate(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    }
}

void incrementMinute() {
    alarmMinute = (alarmMinute + 1) % 60;
    if (alarmSet) {
        lcd.locate(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    }
}
//oppgave 5
void snoozeAlarm() {
    
    speaker = 0; 
    snoozeTimeout.detach();
    autoMuteTimeout.detach();
    snoozeTimeout.attach(&soundAlarm, 300); 
    lcd.locate(0,1);
    lcd.printf("Alarm (S) %02d:%02d", alarmHour, alarmMinute);
}
void soundAlarm() {
    speaker.period(1.0 / 440);
    speaker = 0.5;
    autoMuteTimeout.attach(&muteAlarm, 600); 
    lcd.locate(0,1);
    lcd.printf("Alarm (A) %02d:%02d", alarmHour, alarmMinute);
}

void snoozeMute() {
    speaker = 0; 
    lcd.locate(0,1);
    lcd.printf("                ");
}
//oppg6
void muteAlarm() {
    speaker = 0;
    snoozeTimeout.detach();
    autoMuteTimeout.detach();

    lcd.locate(0,1);
    if (alarmSet) {
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("                ");
    }
}
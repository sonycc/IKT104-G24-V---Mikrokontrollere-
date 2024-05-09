/**
 * @file alarm.cpp
 * @author Arne August Dalene
 */
#include "mbed.h"
#include <cstdio>
#include "geolocation.h"
#include "alarm.h"
#include "main.cpp"


#include "DFRobot_RGBLCD1602.h"
//oppgave3


void soundAlarm(DFRobot_RGBLCD1602& lcd) {
    
    speaker.period(1.0 / 440);
    speaker = 0.5;  

    
    ThisThread::sleep_for(600s); 
    speaker = 0;  
    lcd.clear();
}

void checkAlarm(DFRobot_RGBLCD1602& lcd) {

    time_t seconds = time(NULL);
    struct tm *timeInfo = localtime(&seconds);

    
    if (timeInfo->tm_hour == alarmHour && timeInfo->tm_min == alarmMinute) {
        soundAlarm(lcd);
        lcd.setCursor(0,1);
        lcd.printf("Alarm (A) %02d:%02d", alarmHour, alarmMinute);
    }
}
//oppgave4
void setAlarm(DFRobot_RGBLCD1602& lcd) {
    alarmSet = !alarmSet;
    if (alarmSet) {

        lcd.setCursor(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.setCursor(0,1);
        lcd.printf("                ");
    }
}

void incrementHour(DFRobot_RGBLCD1602& lcd) {
    alarmHour = (alarmHour + 1) % 24;
    if (alarmSet) {
        lcd.setCursor(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    }
}

void incrementMinute(DFRobot_RGBLCD1602& lcd) {
    alarmMinute = (alarmMinute + 1) % 60;
    if (alarmSet) {
        lcd.setCursor(0,1);
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    }
}
//oppgave 5
void snoozeAlarm(DFRobot_RGBLCD1602& lcd) {
    
    speaker = 0; 
    snoozeTimeout.detach();
    autoMuteTimeout.detach();
    snoozeTimeout.attach(&soundAlarm, 300s); 
    lcd.setCursor(0,1);
    lcd.printf("Alarm (S) %02d:%02d", alarmHour, alarmMinute);
}
void soundAlarmSnooze(DFRobot_RGBLCD1602& lcd) {
    speaker.period(1.0 / 440);
    speaker = 0.5;
    autoMuteTimeout.attach(&muteAlarm, 600s); 
    lcd.setCursor(0,1);
    lcd.printf("Alarm (A) %02d:%02d", alarmHour, alarmMinute);
}

void snoozeMute(DFRobot_RGBLCD1602& lcd) {
    speaker = 0; 
    lcd.setCursor(0,1);
    lcd.printf("                ");
}


//oppg6
void muteAlarm(DFRobot_RGBLCD1602& lcd) {
    speaker = 0;
    snoozeTimeout.detach();
    autoMuteTimeout.detach();

    lcd.setCursor(0,1);
    if (alarmSet) {
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("                ");
    }
}
/**
 * @file alarm.cpp
 * @author Arne August Dalene
 */
<<<<<<< HEAD
#include "mbed.h"
#include <cstdio>
#include "geolocation.h"
#include "alarm.h"

//oppgave3
=======
>>>>>>> c3879bc87e8160e6a64917f68a2accc9be9b2d6f

/*
void soundAlarm() {
    
    speaker.period(1.0 / 440);
    speaker = 0.5;  

    
    ThisThread::sleep_for(600000); 
    speaker = 0;  
    lcd.c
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
<<<<<<< HEAD
//oppg6
void muteAlarm() {
    speaker = 0;
    snoozeTimeout.detach();
    autoMuteTimeout.detach();

=======

//oppg6
void muteAlarm() {
    speaker = 0;
    snoozeTimeout.detach();
    autoMuteTimeout.detach();

>>>>>>> c3879bc87e8160e6a64917f68a2accc9be9b2d6f
    lcd.locate(0,1);
    if (alarmSet) {
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("                ");
    }
}

*/
/**
int alarmHour = 0;
int alarmMinute = 0;
bool alarmEnabled = false;

void displayAlarmTime();

void setHour() {
    alarmHour = (alarmHour + 1) % 24;
    displayAlarmTime();
}

void setMinute() {
    alarmMinute = (alarmMinute + 1) % 60;
    displayAlarmTime();
}

void enableAlarm() {
    alarmEnabled = !alarmEnabled;
    displayAlarmTime();
}

void displayAlarmTime() {
    lcd.locate(0, 1); 
    if (alarmEnabled) {
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("Alarm off        "); // Clear the alarm display
    }
}

int alarmHour = 7; 
int alarmMinute = 30;
bool alarmEnabled = false;

Timeout muteTimer;

void muteAlarm() {
    piezo = 0; 
    lcd.locate(0,1);
    lcd.printf("                "); 
}
void soundAlarm() {
    piezo.period(1.0 / 440); 
    piezo = 0.5;

   
    lcd.locate(0,1);
    lcd.printf("Alarm (A)  %02d:%02d", alarmHour, alarmMinute);
}
void checkAlarm() {
    time_t rawtime;
    struct tm *currentTime;
    time(&rawtime);
    currentTime = localtime(&rawtime);

    if (alarmEnabled && 
        currentTime->tm_hour == alarmHour && 
        currentTime->tm_min == alarmMinute) {
        soundAlarm();
    }
}

int alarmHour = 7; 
int alarmMinute = 30;
bool alarmEnabled = false;

Timeout muteTimeout;

void muteAlarm() {
    piezo = 0;
    lcd.locate(0,1);
    lcd.printf("               "); 
}

void soundAlarm() {
    if (alarmEnabled) {
        piezo.period(1.0 / 440); 
        piezo = 0.5; 
        lcd.locate(0,1);
        lcd.printf("Alarm (A)  %02d:%02d", alarmHour, alarmMinute);
        muteTimeout.attach(&muteAlarm, 600); 
    }
}

void checkAlarm() {
    time_t rawtime;
    struct tm *currentTime;
    time(&rawtime);
    currentTime = localtime(&rawtime);
    if (alarmEnabled && currentTime->tm_hour == alarmHour && currentTime->tm_min == alarmMinute) {
        soundAlarm();c
    }
}
*/
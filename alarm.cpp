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



AlarmManager::AlarmManager() 
: snooze_duration(300), mute_duration(600), alarm_time(0), snoozed_until(0), mute_alarm_time(0) {

void snoozeAlarm(DFRobot_RGBLCD1602& lcd) {
    
    speaker = 0; 
    //Timeout.detach();
    //autoMuteTimeout.detach();
    //Timeout.attach(&soundAlarm, 300s); 
    lcd.setCursor(0,1);
    lcd.printf("Alarm (S) %02d:%02d", alarmHour, alarmMinute);
}
void soundAlarmSnooze(DFRobot_RGBLCD1602& lcd) {
    speaker.period(1.0 / 440);
    speaker = 0.5;
    //Timeout.attach(&muteAlarm, 600s); 
    lcd.setCursor(0,1);
    lcd.printf("Alarm (A) %02d:%02d", alarmHour, alarmMinute);
}

void AlarmManager::setAlarm(time_t atime) {
    alarm_time = atime;
    snoozed_until = 0;  
    mute_alarm_time = alarm_time + mute_duration; 
}

void AlarmManager::snoozeAlarm() {
    if (isAlarmActive()) {
        time_t current_time = time(NULL);
        snoozed_until = current_time + snooze_duration;
        printf("Alarm snoozed until %s\n", formatTime(snoozed_until).c_str());
    }
}

void AlarmManager::checkAlarm() {
    time_t current_time = time(NULL);
    if (current_time >= snoozed_until && snoozed_until != 0) {
        activateAlarmSound();
        printf("Alarm snoozed. Next mute time set for %s\n", formatTime(mute_alarm_time).c_str());
        snoozed_until = 0; 
        mute_alarm_time = current_time + mute_duration; 
    }
}

bool AlarmManager::isAlarmActive() {
    time_t current_time = time(NULL);
    return (current_time >= alarm_time && current_time < mute_alarm_time);
}

void AlarmManager::activateAlarmSound() {
    printf("Alarm Sound Activated\n");
}

std::string AlarmManager::formatTime(time_t time) {
    char buffer[30];
    struct tm *timeinfo = localtime(&time);
    strftime(buffer, 30, "%H:%M", timeinfo);
    return std::string(buffer);
}


//oppg6
void muteAlarm(DFRobot_RGBLCD1602& lcd) {
    speaker = 0;
    //snoozeTimeout.detach();
    //autoMuteTimeout.detach();

    lcd.setCursor(0,1);
    if (alarmSet) {
        lcd.printf("Alarm      %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("                ");
    }
}
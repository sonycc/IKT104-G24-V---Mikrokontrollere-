#ifndef ALARM_H
#define ALARM_H

#include "mbed.h"

// Function prototypes
void setupButtons();
void setAlarmTime();
void incrementHours();
void incrementMinutes();
void checkAndSoundAlarm();
void soundAlarm();

// Global variables declared as extern
extern int alarmHour;
extern int alarmMinute;
extern bool alarmSet;

#endif // ALARM_H

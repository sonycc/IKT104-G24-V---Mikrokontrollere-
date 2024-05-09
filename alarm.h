// alarm.h
#ifndef ALARM_H
#define ALARM_H

#include "DFRobot_RGBLCD1602.h"

void clock_1();
void soundAlarm(DFRobot_RGBLCD1602& lcd);
void checkAlarm();
void setAlarm();
void incrementHour();
void incrementMinute();
void muteAlarm();
void snoozeAlarm();
void snoozeMute();
void soundAlarmSnooze(DFRobot_RGBLCD1602& lcd);

#endif

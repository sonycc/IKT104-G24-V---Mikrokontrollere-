// alarm.h
#ifndef ALARM_H
#define ALARM_H

#include "DFRobot_RGBLCD1602.h"

void clock_1();
void soundAlarm(DFRobot_RGBLCD1602& lcd);
void checkAlarm(DFRobot_RGBLCD1602& lcd);
void setAlarm(DFRobot_RGBLCD1602& lcd);
void incrementHour(DFRobot_RGBLCD1602& lcd);
void incrementMinute(DFRobot_RGBLCD1602& lcd);
void muteAlarm(DFRobot_RGBLCD1602& lcd);
void snoozeAlarm(DFRobot_RGBLCD1602& lcd);
void snoozeMute(DFRobot_RGBLCD1602& lcd);
void soundAlarmSnooze(DFRobot_RGBLCD1602& lcd);

#endif

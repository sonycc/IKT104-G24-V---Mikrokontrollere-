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

#include "mbed.h"
#include <ctime>
#include <string>

class AlarmManager {
public:
    // Constructor
    AlarmManager();

    // Sets an alarm time
    void setAlarm(time_t atime);

    // Snoozes the currently active alarm
    void snoozeAlarm();

    // Checks the current alarm status and handles snooze logic
    void checkAlarm();

private:
    time_t alarm_time;        // Time when the alarm is set to ring
    time_t snoozed_until;     // Time until which the alarm is snoozed
    time_t mute_alarm_time;   // Time when the alarm sound will be muted
    const int snooze_duration; // Duration in seconds to snooze the alarm
    const int mute_duration;   // Duration in seconds until the alarm is muted

    // Determines if the alarm is currently active
    bool isAlarmActive();

    // Activates the alarm sound
    void activateAlarmSound();

    // Formats a time value into a human-readable string
    std::string formatTime(time_t time);
};

#endif

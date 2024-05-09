#ifndef ALARM_H
#define ALARM_H

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

class Alarm {
public:
    Alarm(DFRobot_RGBLCD1602 &display);
    void setAlarmTime(int hour, int minute);
    void toggleAlarmEnabled();
    void snooze();
    void mute();
    void checkAlarm();
    void updateDisplay();

private:
    DFRobot_RGBLCD1602& lcd;
    bool alarmEnabled;
    bool alarmActive;
    bool snoozeActive;
    time_t alarmTime;
    time_t snoozeEndTime;
    time_t muteEndTime;

    void soundAlarm();
    void stopAlarm();
};

#endif

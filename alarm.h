#ifndef ALARM_H
#define ALARM_H

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

class Alarm {
public:
    Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd);
    void setAlarm(int hour, int minute);
    void enableAlarm();
    void disableAlarm();
    void snoozeAlarm();
    void muteAlarm();
    void updateDisplay();
    void checkAlarm();
    void handleButtonPresses();
    void setActive();

    volatile bool buttonUP = false;
    volatile bool buttonDOWN = false;
    volatile bool buttonLEFT = false;
    volatile bool buttonRIGHT = false;

private:
    void soundAlarm();

    PwmOut *speaker;
    DFRobot_RGBLCD1602 &lcd;
    Thread thread;
    EventQueue queue;

    int alarmHour;
    int alarmMinute;
    time_t alarmTime;
    bool alarmSet;
    bool alarmActive;
    bool alarmSounding;
    bool alarmSnoozed;

    Timer alarmTimer;

    enum State {
        SET_HOUR,
        SET_MINUTE,
        ENABLE_DISABLE,
        SNOOZE
    } state;
};

#endif // ALARM_H

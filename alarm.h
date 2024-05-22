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
    void soundAlarm();
    void handleButtonPresses();
    void setActive();

    volatile bool buttonUP;
    volatile bool buttonDOWN;
    volatile bool buttonLEFT;
    volatile bool buttonRIGHT;

private:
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
        ENABLE_DISABLE
    } state;

};

#endif // ALARM_H

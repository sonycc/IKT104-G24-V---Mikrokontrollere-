#ifndef ALARM_H
#define ALARM_H

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

class Alarm {
public:
    Alarm(PwmOut *speaker);
    void setAlarm(int hour, int minute);
    void enableAlarm();
    void disableAlarm();
    void snoozeAlarm();
    void muteAlarm();
    void updateDisplay();

private:
    void soundAlarm();
    void checkAlarm();

    PwmOut *speaker;
    Thread thread;
    EventQueue queue;

    int alarmHour;
    int alarmMinute;
    bool alarmSet;
    bool alarmActive;
    bool alarmSnoozed;

    Timer alarmTimer;

    void upButtonHandler();
    void downButtonHandler();
    void rightButtonHandler();
    void leftButtonHandler();

    enum State {
        SET_HOUR,
        SET_MINUTE,
        ENABLE_DISABLE
    } state;
};

#endif // ALARM_H

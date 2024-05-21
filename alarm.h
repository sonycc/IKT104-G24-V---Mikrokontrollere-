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

private:
    void soundAlarm();
    void checkAlarm();
    void upButtonHandler();
    void downButtonHandler();
    void rightButtonHandler();
    void leftButtonHandler();

    PwmOut *speaker;
    DFRobot_RGBLCD1602 &lcd;  // Add a reference to the LCD object
    Thread thread;
    EventQueue queue;

    int alarmHour;
    int alarmMinute;
    bool alarmSet;
    bool alarmActive;
    bool alarmSnoozed;

    Timer alarmTimer;

    enum State {
        SET_HOUR,
        SET_MINUTE,
        ENABLE_DISABLE
    } state;

    // Button definitions
    InterruptIn upButton;
    InterruptIn downButton;
    InterruptIn rightButton;
    InterruptIn leftButton;
};

#endif // ALARM_H

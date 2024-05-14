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

// Global variables
extern int alarmHour;
extern int alarmMinute;
extern bool alarmSet;

#endif // ALARM_H


















/*
#ifndef ALARM_H
#define ALARM_H

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

class AlarmClock {
public:
    AlarmClock(PinName setBtn, PinName incHrBtn, PinName incMinBtn, PinName speakerPin, DFRobot_RGBLCD1602& lcd);
    void start();

private:
    void updateDisplay();
    void setAlarm();
    void incrementHour();
    void incrementMinute();
    void checkAlarm();

    InterruptIn setButton;
    InterruptIn incHourButton;
    InterruptIn incMinuteButton;
    PwmOut speaker;
    DFRobot_RGBLCD1602& lcd;

    int alarmHour;
    int alarmMinute;
    bool alarmSet;

    time_t currentTime;
    tm *localTime;
};

#endif // ALARM_H
*/
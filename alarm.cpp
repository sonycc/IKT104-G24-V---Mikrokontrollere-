#include "alarm.h"

AlarmClock::AlarmClock(PinName setBtn, PinName incHrBtn, PinName incMinBtn, PinName speakerPin, DFRobot_RGBLCD1602& lcd) 
    : setButton(setBtn), incHourButton(incHrBtn), incMinuteButton(incMinBtn), speaker(speakerPin), lcd(lcd) {
    alarmHour = 0;
    alarmMinute = 0;
    alarmSet = false;

    setButton.fall(callback(this, &AlarmClock::setAlarm));
    incHourButton.fall(callback(this, &AlarmClock::incrementHour));
    incMinuteButton.fall(callback(this, &AlarmClock::incrementMinute));
}

void AlarmClock::start() {
    while (true) {
        currentTime = time(NULL);
        localTime = localtime(&currentTime);
        updateDisplay();
        checkAlarm();
        ThisThread::sleep_for(1s);
    }
}

void AlarmClock::updateDisplay() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.printf("Time: %02d:%02d:%02d", localTime->tm_hour, localTime->tm_min, localTime->tm_sec);

    if (alarmSet) {
        lcd.setCursor(0, 1);
        lcd.printf("Alarm %02d:%02d", alarmHour, alarmMinute);
    }
}

void AlarmClock::setAlarm() {
    alarmSet = !alarmSet;
    if (alarmSet) {
        printf("Alarm set for %02d:%02d\n", alarmHour, alarmMinute);
    } else {
        printf("Alarm disabled\n");
        speaker = 0.0;
    }
}

void AlarmClock::incrementHour() {
    if (++alarmHour == 24) {
        alarmHour = 0;
    }
    updateDisplay();
}

void AlarmClock::incrementMinute() {
    if (++alarmMinute == 60) {
        alarmMinute = 0;
    }
    updateDisplay();
}

void AlarmClock::checkAlarm() {
    if (alarmSet && localTime->tm_hour == alarmHour && localTime->tm_min == alarmMinute && localTime->tm_sec == 0) {
        speaker.period(1.0 / 1000.0); // 1 kHz frequency
        speaker = 0.5; // 50% duty cycle - square wave
    } else {
        speaker = 0.0;
    }
}

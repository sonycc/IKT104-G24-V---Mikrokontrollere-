#include "alarm.h"
#include <ctime>

Alarm::Alarm(DFRobot_RGBLCD1602 &display) : lcd(display), alarmEnabled(false), alarmActive(false), snoozeActive(false) {}

void Alarm::setAlarmTime(int hour, int minute) {
    struct tm t;
    time_t now = time(NULL);
    localtime_r(&now, &t);
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = 0;
    alarmTime = mktime(&t);
    alarmEnabled = true;
    updateDisplay();
}

void Alarm::toggleAlarmEnabled() {
    alarmEnabled = !alarmEnabled;
    updateDisplay();
}

void Alarm::snooze() {
    if (alarmActive) {
        time_t now = time(NULL);
        snoozeEndTime = now + 300; // 5 minutes snooze
        snoozeActive = true;
        stopAlarm();
    }
}

void Alarm::mute() {
    stopAlarm();
}

void Alarm::checkAlarm() {
    time_t now = time(NULL);
    if (alarmEnabled && now >= alarmTime && now < alarmTime + 600) { // 10 minutes active period
        if (!snoozeActive || now >= snoozeEndTime) {
            soundAlarm();
            alarmActive = true;
            snoozeActive = false;
        }
    } else {
        stopAlarm();
    }
}

void Alarm::updateDisplay() {
    lcd.clear();
    char buffer[16];
    if (alarmEnabled) {
        strftime(buffer, sizeof(buffer), "%H:%M", localtime(&alarmTime));
        lcd.setCursor(0, 1);
        if (alarmActive) {
            lcd.printf("Alarm (A) %s", buffer);
        } else if (snoozeActive) {
            lcd.printf("Alarm (S) %s", buffer);
        } else {
            lcd.printf("Alarm %s", buffer);
        }
    }
}

void Alarm::soundAlarm() {
    // Code to start sound
    lcd.setCursor(0, 1);
    lcd.printf("Alarm active");
}

void Alarm::stopAlarm() {
    alarmActive = false;
    snoozeActive = false;
    muteEndTime = 0;
    updateDisplay();
    // Code to stop sound
}

// More methods and features as required...

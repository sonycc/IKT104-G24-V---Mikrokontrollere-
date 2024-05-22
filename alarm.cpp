#include "alarm.h"
#include <chrono>

using namespace std::chrono_literals;

Alarm::Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd)
    : speaker(speaker), lcd(lcd), alarmSet(false), alarmActive(false), alarmSnoozed(false), state(SET_HOUR),
      buttonUP(false), buttonDOWN(false), buttonLEFT(false), buttonRIGHT(false) {
    thread.start(callback(&queue, &EventQueue::dispatch_forever));
    queue.call_every(1s, callback(this, &Alarm::checkAlarm));
}

void Alarm::setAlarm(int hour, int minute) {
    alarmHour = hour;
    alarmMinute = minute;
    alarmSet = true;
    updateDisplay();
}

void Alarm::enableAlarm() {
    alarmSet = true;
    alarmActive = false;  // Initially not active until the alarm time is reached
    updateDisplay();
}

void Alarm::disableAlarm() {
    alarmSet = false;
    lcd.setCursor(0, 1);
    lcd.printf("                "); // Clear line 2
}

void Alarm::snoozeAlarm() {
    if (alarmActive) {
        alarmSnoozed = true;
        alarmActive = false;
        alarmTimer.reset();
        updateDisplay();
    }
}

void Alarm::muteAlarm() {
    alarmActive = false;
    alarmSnoozed = false;
    speaker->write(0.0f);
    updateDisplay();
}

void Alarm::updateDisplay() {
    lcd.setCursor(0, 1);
    if (alarmSnoozed) {
        lcd.printf("Alarm (S)  %02d:%02d", alarmHour, alarmMinute);
    } else if (alarmActive) {
        lcd.printf("Alarm (A)  %02d:%02d", alarmHour, alarmMinute);
    } else if (alarmSet) {
        lcd.printf("Alarm (E)  %02d:%02d", alarmHour, alarmMinute);
    } else {
        lcd.printf("                "); // Clear line 2
    }
}

void Alarm::soundAlarm() {
    speaker->write(0.5f); // Sound the alarm
    wait_us(100000);
    speaker->write(0.0f);
    wait_us(100000);
}

void Alarm::checkAlarm() {
    time_t now = time(NULL);
    struct tm *now_tm = localtime(&now);

    if (alarmSet && now_tm->tm_hour == alarmHour && now_tm->tm_min == alarmMinute) {
        if (!alarmActive) {
            alarmActive = true;
            alarmTimer.start();
            updateDisplay();
            soundAlarm();
        }
    }

    auto elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(alarmTimer.elapsed_time()).count();

    if (alarmActive && elapsed_time >= 600) { // Auto-mute after 10 minutes
        muteAlarm();
    }

    if (alarmSnoozed && elapsed_time >= 300) { // Snooze for 5 minutes
        alarmActive = true;
        alarmSnoozed = false;
        alarmTimer.reset();
        updateDisplay();
        soundAlarm();
    }
}

void Alarm::handleButtonPresses() {
    if (buttonUP) {
        buttonUP = false;
        if (state == SET_HOUR) {
            alarmHour = (alarmHour + 1) % 24;
        } else if (state == SET_MINUTE) {
            alarmMinute = (alarmMinute + 1) % 60;
        }
        updateDisplay();
    }
    if (buttonDOWN) {
        buttonDOWN = false;
        if (state == SET_HOUR) {
            alarmHour = (alarmHour - 1 + 24) % 24;
        } else if (state == SET_MINUTE) {
            alarmMinute = (alarmMinute - 1 + 60) % 60;
        }
        updateDisplay();
    }
    if (buttonRIGHT) {
        buttonRIGHT = false;
        if (state == SET_HOUR) {
            state = SET_MINUTE;
        } else if (state == SET_MINUTE) {
            state = ENABLE_DISABLE;
            setAlarm(alarmHour, alarmMinute);
        } else if (state == ENABLE_DISABLE) {
            enableAlarm();
            state = SNOOZE;  // Move to snooze state
        } else if (state == SNOOZE) {
            if (alarmActive) {
                snoozeAlarm();
            }
            state = SET_HOUR;  // Loop back to setting the hour
        }
        updateDisplay();
    }
    if (buttonLEFT) {
        buttonLEFT = false;
        if (alarmActive) {
            snoozeAlarm();
        } else {
            muteAlarm();
        }
        updateDisplay();
    }
}

void Alarm::setActive() {
    if (!alarmActive && alarmSet) {
        alarmActive = true;
        updateDisplay();
    }
}

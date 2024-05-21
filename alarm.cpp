#include "alarm.h"
#include <chrono>

using namespace std::chrono_literals;

<<<<<<< HEAD
Alarm::Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd)
    : speaker(speaker), lcd(lcd), alarmSet(false), alarmActive(false), alarmSnoozed(false), state(SET_HOUR),
      upButton(D1), downButton(D2), rightButton(D3), leftButton(D4) {
=======
extern DFRobot_RGBLCD1602 lcd;

Alarm::Alarm(PwmOut *speaker)
    : speaker(speaker), alarmSet(false), alarmActive(false), alarmSnoozed(false), state(SET_HOUR),
      upButton(D1), downButton(D2), rightButton(D4), leftButton(D5) {
>>>>>>> 0ba01d7e99425a77da0b77cd19321f07bfbc3097
    thread.start(callback(&queue, &EventQueue::dispatch_forever));

    upButton.rise(callback(this, &Alarm::upButtonHandler));
    downButton.rise(callback(this, &Alarm::downButtonHandler));
    rightButton.rise(callback(this, &Alarm::rightButtonHandler));
    leftButton.rise(callback(this, &Alarm::leftButtonHandler));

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
    lcd.clear();  // Clear the display before updating
    lcd.setCursor(0, 0);  // Set cursor to the first line
    if (alarmSnoozed) {
        lcd.printf("Alarm (S)  ");
    } else if (alarmActive) {
        lcd.printf("Alarm (A)  ");
    } else if (alarmSet) {
        lcd.printf("Alarm      ");
    } else {
        lcd.printf("                "); // Clear line 1 if no alarm is set
    }
    lcd.setCursor(0, 1);  // Set cursor to the second line
    if (alarmSet) {
        lcd.printf("%02d:%02d", alarmHour, alarmMinute);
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
        alarmActive = true;
        alarmTimer.start();
        updateDisplay();
        soundAlarm();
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

void Alarm::upButtonHandler() {
    if (state == SET_HOUR) {
        alarmHour = (alarmHour + 1) % 24;
    } else if (state == SET_MINUTE) {
        alarmMinute = (alarmMinute + 1) % 60;
    }
    updateDisplay();
}

void Alarm::downButtonHandler() {
    if (state == SET_HOUR) {
        alarmHour = (alarmHour - 1 + 24) % 24;
    } else if (state == SET_MINUTE) {
        alarmMinute = (alarmMinute - 1 + 60) % 60;
    }
    updateDisplay();
}

void Alarm::rightButtonHandler() {
    if (state == SET_HOUR) {
        state = SET_MINUTE;
    } else if (state == SET_MINUTE) {
        state = ENABLE_DISABLE;
        setAlarm(alarmHour, alarmMinute);
    } else if (state == ENABLE_DISABLE) {
        enableAlarm();
    }
}

void Alarm::leftButtonHandler() {
    if (alarmActive) {
        snoozeAlarm();
    } else {
        muteAlarm();
    }
}

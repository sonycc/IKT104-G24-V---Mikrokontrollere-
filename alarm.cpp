#include "alarm.h"
#include <chrono>
#include "ostream"
#include "iostream"

//test

using namespace std::chrono_literals;

Alarm::Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd)
    : speaker(speaker),
    lcd(lcd),
    alarmSet(false),
    alarmActive(false),
    alarmSnoozed(false),
    state(SET_HOUR)
    {
    thread.start(callback(&queue, &EventQueue::dispatch_forever));
    queue.call_every(1s, callback(this, &Alarm::checkAlarm));
    }

void Alarm::setAlarm(int hour, int minute) {
    alarmHour = hour;
    alarmMinute = minute;


    struct tm alarm_tm = {};
    time_t now = time(NULL);
    alarm_tm = *localtime(&now);
    alarm_tm.tm_hour = hour;
    alarm_tm.tm_min = minute;
    alarm_tm.tm_sec = 0;

    //convert alarm time to UNIX timestamp
    alarmTime = mktime(&alarm_tm);

    std::cout << "Current time: " << now << " (" << ctime(&now) << ")";
    std::cout << "Alarm time: " << alarmTime << " (" << ctime(&alarmTime) << ")";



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
    time_t now = time(NULL);
    struct tm *now_tm = localtime(&now);

    lcd.setCursor(0, 0);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", now_tm);
    lcd.printf("Time: %s\n", buffer);

    lcd.setCursor(0, 1);
    if (alarmSnoozed) {
        lcd.printf("Alarm (S)  ");
    } else if (alarmActive) {
        lcd.printf("Alarm (A)  ");
    } else if (alarmSet) {
        lcd.printf("Alarm (E)  ");
    } else {
        lcd.printf("                "); // Clear line 2
    }
    if (alarmSet) {
        lcd.printf("%02d:%02d", alarmHour, alarmMinute);
        if (state == SET_HOUR) {
            lcd.setCursor(12, 1);
            lcd.cursor();
            lcd.blink();
        }
        else if (state == SET_MINUTE) {
            lcd.setCursor(15, 1);
            lcd.cursor();
            lcd.blink();

        }
        else if (state == ENABLE_DISABLE) {
            lcd.setCursor(7, 1);
            lcd.cursor();
            lcd.blink();
        }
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
   

    if (alarmSet && now >= alarmTime && !alarmActive) {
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

void Alarm::handleButtonPresses() {
    if (buttonUP) {
        buttonUP = false;

        if (alarmSounding) {
            if (alarmActive) {
                snoozeAlarm();
            }
        }else {
            if (state == SET_HOUR) {
                alarmHour = (alarmHour + 1) % 24;
            } else if (state == SET_MINUTE) {
                alarmMinute = (alarmMinute + 1) % 60;
            } else if (state == ENABLE_DISABLE) {
                alarmActive = !alarmActive;
            }
            updateDisplay();

        }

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

        if (alarmSounding) {
                muteAlarm();
        }else {
            if (!alarmActive) {
                if (state == SET_HOUR) {
                    state = SET_MINUTE;
                } else if (state == SET_MINUTE) {
                    state = ENABLE_DISABLE;
                    setAlarm(alarmHour, alarmMinute);
                } else if (state == ENABLE_DISABLE) {
                    enableAlarm();
                }
            }
        }


    }
    if (buttonLEFT) {
        buttonLEFT = false;
        if (!alarmActive) {
            if (state == ENABLE_DISABLE) {
                state = SET_MINUTE;
                disableAlarm();
            } else if (state == SET_MINUTE) {
                state = SET_HOUR;
            } else if (state == SET_HOUR) {
                enableAlarm();
            }
        }
    }
}

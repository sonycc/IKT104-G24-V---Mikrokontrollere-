#include "alarm.h"
#include <chrono>
#include <ctime>
#include <cstdio>  
#include <ostream>
#include <iostream>

using namespace std::chrono_literals;

Alarm::Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd)
    : speaker(speaker),
      lcd(lcd),
      alarmSet(false),
      alarmActive(false),
      alarmSnoozed(false),
      state(SET_HOUR),
      buttonUP(false),
      buttonDOWN(false),
      buttonLEFT(false),
      buttonRIGHT(false)
{
    thread.start(callback(&queue, &EventQueue::dispatch_forever));
    queue.call_every(1s, callback(this, &Alarm::checkAlarm));
}

void Alarm::setAlarm(int hour, int minute) {
    time_t now = time(NULL);
    struct tm *alarm_tm = localtime(&now);

    if (hour < alarm_tm->tm_hour || (hour == alarm_tm->tm_hour && minute <= alarm_tm->tm_min)) {
        alarm_tm->tm_mday += 1;  // Set for the next day if the time has already passed today
    }

    alarm_tm->tm_hour = hour;
    alarm_tm->tm_min = minute;
    alarm_tm->tm_sec = 0;
    alarmTime = mktime(alarm_tm);

    

    std::cout << "Current time: " << now << " (" << ctime(&now) << ")";
    std::cout << "Alarm time: " << alarmTime << " (" << ctime(&alarmTime) << ")";

    alarmSet = true;
    alarmActive = false; 
    alarmSnoozed = false; 
    alarmTimer.stop();  
    alarmTimer.reset();
    updateDisplay();
}

void Alarm::enableAlarm() {
    alarmSet = true;
    updateDisplay();
}

void Alarm::disableAlarm() {
    alarmSet = false;
    lcd.setCursor(0, 1);
    lcd.printf("                ");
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
        lcd.printf("Alarm (S)  ");
    } else if (alarmActive) {
        lcd.printf("Alarm (A)  ");
    } else if (alarmSet) {
        lcd.printf("Alarm (E)  ");
    } else {
        lcd.printf("Alarm disabled");
    }
    if (alarmSet) {
        struct tm *alarm_tm = localtime(&alarmTime);
        lcd.printf("%02d:%02d", alarm_tm->tm_hour, alarm_tm->tm_min);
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
    speaker->write(0.5f);
    wait_us(100000);
    speaker->write(0.0f);
    wait_us(100000);
}

void Alarm::checkAlarm() {
    time_t now = time(NULL);
    if (alarmSet && now >= alarmTime) {
        alarmActive = true;
        alarmTimer.start();
        updateDisplay();
        soundAlarm();
    }
    auto elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(alarmTimer.elapsed_time()).count();
    if (alarmActive && elapsed_time >= 600) {
        muteAlarm();
    }
    if (alarmSnoozed && elapsed_time >= 300) {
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
        printf("Processing button UP\n");  // Debug print
        if (alarmActive) {
            snoozeAlarm();
        } else {
            if (state == SET_HOUR) {
                struct tm *alarm_tm = localtime(&alarmTime);
                alarm_tm->tm_hour = (alarm_tm->tm_hour + 1) % 24;
                alarmTime = mktime(alarm_tm);
                printf("New hour: %d\n", alarm_tm->tm_hour);  // Debug print
            } else if (state == SET_MINUTE) {
                struct tm *alarm_tm = localtime(&alarmTime);
                alarm_tm->tm_min = (alarm_tm->tm_min + 1) % 60;
                alarmTime = mktime(alarm_tm);
                printf("New minute: %d\n", alarm_tm->tm_min);  // Debug print
            }
            updateDisplay();
        }
    }
    if (buttonDOWN) {
        buttonDOWN = false;
        printf("Processing button DOWN\n");  // Debug print
        if (state == SET_HOUR) {
            struct tm *alarm_tm = localtime(&alarmTime);
            alarm_tm->tm_hour = (alarm_tm->tm_hour - 1 + 24) % 24;
            alarmTime = mktime(alarm_tm);
            printf("New hour: %d\n", alarm_tm->tm_hour);  // Debug print
        } else if (state == SET_MINUTE) {
            struct tm *alarm_tm = localtime(&alarmTime);
            alarm_tm->tm_min = (alarm_tm->tm_min - 1 + 60) % 60;
            alarmTime = mktime(alarm_tm);
            printf("New minute: %d\n", alarm_tm->tm_min);  // Debug print
        }
        updateDisplay();
    }
    if (buttonRIGHT) {
        buttonRIGHT = false;
        printf("Processing button RIGHT\n");  // Debug print
        if (alarmActive) {
            printf("Muting alarm\n");
            muteAlarm();
        } else {
            if (!alarmActive) {
                if (state == SET_HOUR) {
                    state = SET_MINUTE;
                    lcd.setCursor(15, 1);
                    lcd.cursor();
                    lcd.blink();
                    printf("State set to minute\n");
                } else if (state == SET_MINUTE) {
                    state = ENABLE_DISABLE;
                    lcd.setCursor(7, 1);
                    lcd.cursor();
                    lcd.blink();
                    setAlarm(alarmHour, alarmMinute);
                } else if (state == ENABLE_DISABLE) {
                    enableAlarm();
                }
            }
        }
    }
    if (buttonLEFT) {
        buttonLEFT = false;
        printf("Processing button LEFT\n");  // Debug print
        if (!alarmActive) {
            if (state == ENABLE_DISABLE) {
                state = SET_MINUTE;
                lcd.setCursor(15, 1);
                lcd.cursor();
                lcd.blink();
                disableAlarm();
            } else if (state == SET_MINUTE) {
                state = SET_HOUR;
                lcd.setCursor(12, 1);
                lcd.cursor();
                lcd.blink();
            } else if (state == SET_HOUR) {
                enableAlarm();
            }
        }
    }
}
/**
*@file alarm.cpp
*@author Arne Dalene
*/

#include "alarm.h"
#include <chrono>
#include <ctime>
#include <cstdio>
#include <iostream>

using namespace std::chrono_literals;
// Constructor for the alarm class
Alarm::Alarm(PwmOut *speaker, DFRobot_RGBLCD1602 &lcd)
    : speaker(speaker),
      lcd(lcd),
      alarmSet(false),
      alarmEnabled(true),
      alarmActive(false),
      alarmSnoozed(false),
      state(SWITCH_MODE),
      mode(MODE_A),
      buttonUP(false),
      buttonDOWN(false),
      buttonLEFT(false),
      buttonRIGHT(false)
{
    thread.start(callback(&queue, &EventQueue::dispatch_forever));
    queue.call_every(1s, callback(this, &Alarm::checkAlarm));
    updateDisplay();
}
// Set the alarm time
void Alarm::setAlarm(int hour, int minute) {
    alarmHour = hour;
    alarmMinute = minute;

    time_t now = time(NULL);
    struct tm *alarm_tm = localtime(&now);

    if (hour < alarm_tm->tm_hour || (hour == alarm_tm->tm_hour && minute <= alarm_tm->tm_min)) {
        alarm_tm->tm_mday += 1;  // Set for the next day if the time has already passed today
    }

    alarm_tm->tm_hour = hour;
    alarm_tm->tm_min = minute;
    alarm_tm->tm_sec = 0;
    alarmTime = mktime(alarm_tm);
// Print the current time and the set alarm time
    std::cout << "Current unix time: " << now << ", " << ctime(&now);
    std::cout << "Alarm unix time: " << alarmTime << ", Alarm is set to:" << alarm_tm->tm_hour << ":" << alarm_tm->tm_min << std::endl;
 
 // Update alarm status
    alarmSet = true;
    alarmActive = false;
    alarmSnoozed = false;
    
    // Stop and reset the timers
    alarmTimer.stop();
    alarmTimer.reset();
    snoozeTimer.stop();
    snoozeTimer.reset();
    
    // Update the display
    updateDisplay();
}

void Alarm::enableAlarm() {
    alarmEnabled = true;
    updateDisplay();
}

void Alarm::disableAlarm() {
    alarmEnabled = false;
    lcd.setCursor(0, 1);
    lcd.printf("Disabled alarm");
}

void Alarm::snoozeAlarm() {
    if (alarmActive) {
        alarmSnoozed = true;
        alarmActive = false;
        snoozeTimer.reset();
        snoozeTimer.start();
        speaker->write(0.0f);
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
    switch (mode) {
        case MODE_A:
            lcd.printf("Alarm(A)    ");  
            break;
        case MODE_E:
            lcd.printf("Alarm(E)");
            if (alarmEnabled) {
                lcd.printf("On");
            } else {
                lcd.printf("Off");
            }
            break;
        case MODE_S:
            lcd.printf("Alarm(S)    "); 
            break;
        case MODE_M:
            lcd.printf("Alarm(M)    "); 
            break;
    }
    if (alarmSet) {
        lcd.setCursor(11, 1); 
        lcd.printf("%02d:%02d", alarmHour, alarmMinute);
    }
    if (mode == MODE_E) {
        if (state == SET_HOUR) {
            lcd.setCursor(12, 1);  // Adjust cursor position
        } else if (state == SET_MINUTE) {
            lcd.setCursor(15, 1); 
        } else if (state == SET_ENABLE_DISABLE) {
            lcd.setCursor(8, 1); 
        }
        lcd.cursor();
        lcd.blink();
    } else {
        lcd.noCursor();
        lcd.stopBlink();
    }
}

void Alarm::soundAlarm() {
    speaker->write(0.5f);// Turn on the speaker
}
// Check if its time to activate the alarm
void Alarm::checkAlarm() {
    time_t now = time(NULL);
    struct tm *now_tm = localtime(&now);
 // Check if the current time = the alarm time
    if (alarmSet && alarmEnabled && now_tm->tm_hour == alarmHour && now_tm->tm_min == alarmMinute) {
        if (!alarmActive && !alarmSnoozed) {
            alarmActive = true;
            alarmTimer.start();
            updateDisplay();
        }
        if (alarmActive) {
            soundAlarm();
        }
    }

    auto elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(alarmTimer.elapsed_time()).count();
    auto snooze_elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(snoozeTimer.elapsed_time()).count();

    if (alarmActive && elapsed_time >= 600) {
        muteAlarm();
    }

    if (alarmSnoozed && snooze_elapsed_time >= 60) {
        alarmActive = true;
        alarmSnoozed = false;
        snoozeTimer.reset();
        updateDisplay();
        soundAlarm();
    }
}
//handle the different buttons
void Alarm::handleButtonPresses() {
    if (buttonUP) {
        buttonUP = false;
        printf("Processing button UP\n");
        if (mode == MODE_E) {
            if (state == SET_HOUR) {
                alarmHour = (alarmHour + 1) % 24;
                printf("Alarm %d:%d\n", alarmHour, alarmMinute);
            } else if (state == SET_MINUTE) {
                alarmMinute = (alarmMinute + 1) % 60;
                printf("Alarm %d:%d\n", alarmHour, alarmMinute);
            } else if (state == SET_ENABLE_DISABLE) {
                alarmEnabled = !alarmEnabled;
                printf("Alarm enabled: %d\n", alarmEnabled);
            }
            setAlarm(alarmHour, alarmMinute);
            updateDisplay();
        }
    }
    if (buttonDOWN) {
        buttonDOWN = false;
        printf("Processing button DOWN\n");
        if (mode == MODE_E) {
            if (state == SET_HOUR) {
                alarmHour = (alarmHour - 1 + 24) % 24;
                printf("Alarm %d:%d\n", alarmHour, alarmMinute);
            } else if (state == SET_MINUTE) {
                alarmMinute = (alarmMinute - 1 + 60) % 60;
                printf("Alarm %d:%d\n", alarmHour, alarmMinute);
            } else if (state == SET_ENABLE_DISABLE) {
                alarmEnabled = !alarmEnabled;
                printf("Alarm enabled: %d\n", alarmEnabled);
            }
            setAlarm(alarmHour, alarmMinute);
            updateDisplay();
        }
    }
    if (buttonRIGHT) {
        buttonRIGHT = false;
        printf("Processing button RIGHT\n");
        if (mode == MODE_E) {
            if (state == SET_HOUR) {
                state = SET_MINUTE;
            } else if (state == SET_MINUTE) {
                state = SET_ENABLE_DISABLE;
            } else if (state == SET_ENABLE_DISABLE) {
                state = SET_HOUR;
            }
        }
        updateDisplay();
    }
    if (buttonLEFT) {
        buttonLEFT = false;
        printf("Processing button LEFT\n");
        mode = static_cast<Mode>((mode + 1) % 4);
        updateDisplay();
        switch (mode) {
            case MODE_E:
                setAlarm(alarmHour, alarmMinute);
                state = SET_HOUR; 
                break;
            case MODE_S:
                snoozeAlarm();
                break;
            case MODE_M:
                muteAlarm();
                break;
            default:
                break;
        }
    }
}

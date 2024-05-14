#include "alarm.h"

// Define the buttons
extern InterruptIn setButton;
extern InterruptIn incHourButton;
extern InterruptIn incMinuteButton;

// Define the speaker output
extern PwmOut speaker;

// Define global variables
int alarmHour = 0;
int alarmMinute = 0;
bool alarmSet = false;

void setupButtons() {
    // Attach button interrupts
    setButton.rise(&setAlarmTime);
    incHourButton.rise(&incrementHours);
    incMinuteButton.rise(&incrementMinutes);
}

void setAlarmTime() {
    // Toggle alarm set state
    alarmSet = !alarmSet;
    if (alarmSet) {
        printf("Alarm set for %02d:%02d\n", alarmHour, alarmMinute);
    } else {
        printf("Alarm disabled\n");
    }
}

void incrementHours() {
    alarmHour = (alarmHour + 1) % 24; // Increment hours and wrap around at 24
    printf("Alarm hours set to: %d\n", alarmHour);
}

void incrementMinutes() {
    alarmMinute = (alarmMinute + 1) % 60; // Increment minutes and wrap around at 60
    printf("Alarm minutes set to: %d\n", alarmMinute);
}

void soundAlarm() {
    // Set the frequency and duty cycle for the piezo speaker
    speaker.period(1.0 / 1000.0); // 1000 Hz frequency
    speaker.write(0.5); // 50% duty cycle

    // Keep the alarm sounding for 1 second
    ThisThread::sleep_for(1s);

    // Turn off the piezo speaker
    speaker.write(0.0);
}

void checkAndSoundAlarm() {
    // Get the current time (this is just a placeholder, replace with actual time fetching)
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);

    int currentHour = timeinfo->tm_hour;
    int currentMinute = timeinfo->tm_min;

    // Check if the current time matches the alarm time
    if (alarmSet && currentHour == alarmHour && currentMinute == alarmMinute) {
        // Sound the alarm
        soundAlarm();
    }
}


















/*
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
*/
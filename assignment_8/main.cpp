#include "mbed.h"

// Struct to hold minute counter, second counter, and mutex
typedef struct {
    int minutes;
    int seconds;
    Mutex mutex;
} Clock;

// Function instanciation
void increase_minute(Clock *clock);
void increase_second(Clock *clock);
void print_clock(Clock *clock);

int main() {
    // Create an instance of the Clock struct
    Clock clock_instance = {0, 0};

    // Create threads, using default values for everything.
    Thread thread1(osPriorityHigh);
    Thread thread2(osPriorityHigh);
    Thread thread3;
    
    // Start the threads
    thread1.start(callback(increase_minute, &clock_instance));
    thread2.start(callback(increase_second, &clock_instance));
    thread3.start(callback(print_clock, &clock_instance));

    // Wait for threads to finish
    thread1.join();
    thread2.join();
    thread3.join();
    
    return 0;
}

// Function to increase the minute counter once per minute
void increase_minute(Clock *clock) {
    while (true) {
        ThisThread::sleep_for(60000); // Sleep for 1 minute
        clock->mutex.lock();
        clock->minutes++;
        clock->mutex.unlock();
    }
}

// Function to increase the second counter once per second
void increase_second(Clock *clock) {
    while (true) {
        ThisThread::sleep_for(1000); // Sleep for 1 second
        clock->mutex.lock();
        clock->seconds++;
        if (clock->seconds == 60) { // Check if we need to roll over the second counter
            clock->seconds = 0;
        }
        clock->mutex.unlock();
    }
}

// Function to print the current clock value twice per second
void print_clock(Clock *clock) {
    while (true) {
        clock->mutex.lock();
        printf("Current time: %d:%d\n", clock->minutes, clock->seconds);
        clock->mutex.unlock();
        ThisThread::sleep_for(500); // Sleep for 0.5 second
    }
}

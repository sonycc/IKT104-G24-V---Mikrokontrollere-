#include "mbed.h"

// Maximum number of element the application buffer can contain
#define MAXIMUM_BUFFER_SIZE                                                  32

// Create a DigitalOutput object to toggle an LED whenever data is received.
//static DigitalOut led(LED1);
static DigitalOut led(D0);

// Create a BufferedSerial object with a default baud rate.
static BufferedSerial serial_port(USBTX, USBRX);

int main(void)
{
    // Set desired properties (115200-8-N-1).
    serial_port.set_baud(115200);
    serial_port.set_format(
        /* bits */ 8,
        /* parity */ BufferedSerial::None,
        /* stop bit */ 1
    );

    // Application buffer to receive the data
    char buf[MAXIMUM_BUFFER_SIZE] = {0};
    
    
    while (1) {
        if (serial_port.readable()) {

            serial_port.read(buf, sizeof(buf));

            // Toggle the LED.
            //led = !led;

            
        if (buf[0] == '1'){
            led = true;
        }

        if (buf[0] == '0'){
            led = false;
        }

            // Echo the input back to the terminal.
            serial_port.write(buf, 1);
        }


    }
}
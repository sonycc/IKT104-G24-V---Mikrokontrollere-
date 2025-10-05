#include "mbed.h"
#include <cstdio>



// in Reference manual RM0351 Table 1 and offset in section 8.5.
#define PORT_C_MODE *(uint32_t *)(0x48000800 + 0x00)
#define PORT_C_PULL *(uint32_t *)(0x48000800 + 0x0C)
#define PORT_C_OUTPUT *(uint32_t *)(0x48000800 + 0x14)


#define I2C2_SDA PB_11
#define I2C2_SCL PB_10
#define LSM6DSL_ADDRESS 0xD4

const char WHO_AM_I = 0x0F;         // Read value is fixed at 0x6A
const char CTRL1_XL = 0x10;         // Linear acceleration sensor control register 1
const char OUTX_L_XL = 0x28;        // X-axis LSB, can jstu add the complete size of x,y and z data combined later on
#define ODR_104_HZ 0x40             // Power-on and 104 Hz output data rate
#define ODR_MASK 0xF0               // Mask for b7-b4
#define FS_PLUS_MINUS_2G 0x00       // Plus/minus 2G
#define FS_MASK 0x0C                // Mask for b3-b2

#define ACC_SENSIVITY_FS_2G 0.061

// Declare some helper functions
int read_reg(I2C &i2c, const char *reg, int len, char *buf);
int get_acc_data_raw(I2C &i2c, int16_t *xyz_raw);
int get_acc_sensitivity(I2C &i2c, float *sens);
int get_acc_data_g(I2C &i2c, float *xyz_g);




// Struct to hold minute counter, second counter, and mutex
// Mail structure for accelerometer data
typedef struct {
    float x;
    float y;
    float z;
} AccelerometerData;

bool LED;

// Function instanciation
void Blinky();
void read_mail();
void read_accelerometer();


// Global variables
Mail<AccelerometerData, 16> mail_box;

// Create the I2C instance, can be used for all devices on I2C2
I2C i2c(I2C2_SDA, I2C2_SCL);


int main() {

    
    // Request the WHO_AM_I register
    i2c.write(LSM6DSL_ADDRESS, &WHO_AM_I, 1);

    // Read the response
    char id = 0x00;
    i2c.read(LSM6DSL_ADDRESS, &id, 1);

    // Response should be 0x6A.
    printf("Who am I register value: 0x%02X (expected value is 0x6A)\n", id);

    // Configure accelerometer output data rate and select full-scale range.
    const char ODR_XL_FS_XL[] = {CTRL1_XL, (ODR_104_HZ | FS_PLUS_MINUS_2G)};

    i2c.write(LSM6DSL_ADDRESS, ODR_XL_FS_XL, 2);


    // Create threads, using default values for everything.
    Thread thread1;
    Thread thread2;
    Thread thread3;
    
    // Start the threads
    thread1.start(callback(Blinky));
    thread2.start(callback(read_mail));
    thread3.start(callback(read_accelerometer));





    // Wait for threads to finish
    thread1.join();
    thread2.join();
    thread3.join();
    
    return 0;
}





// Function to increase the minute counter once per minute
void Blinky() {
    // Enable GPIO port C clocks.
    // This is required for the GPIOs to function.
    __HAL_RCC_GPIOC_CLK_ENABLE();

    // Set port C pin 5 as output by setting bit 10 and clearing bit 11
    // Refer to RM0351 section 8.5.1.
    PORT_C_MODE |= (1 << 0);
    PORT_C_MODE &= ~(1 << 1);

    bool pressed;

    while (true) {

    pressed = !pressed;

    if (pressed) {
        PORT_C_OUTPUT |= (1 << 0); // Set bit 0
        //    printf("pressed\n");

    }
    else {
        PORT_C_OUTPUT &= ~(1 << 0); // Clear bit 0
        //    printf("not pressed\n");

    }


    ThisThread::sleep_for(1s);
    }
}

void read_mail() {
    while (true) {
        // Wait here until a mail has arrived
        // Note that Kernel::wait_for_u32_forever is just magic word for
        // 0xFFFFFFFFms i.e., wait forever
        AccelerometerData *mail = mail_box.try_get_for(Kernel::wait_for_u32_forever);

        // Pointer check not needed here because of wait forever, but good practice
        if (mail != nullptr) {
            printf("Accelerometer data: x = %.2fg, y = %.2fg, z = %0.2fg\n",
                    mail->x, mail->y, mail->z);

            // *NOTE* It is very important to free mail item when finished with it
            if (mail_box.free(mail) != osOK) {
                printf("Failed to free mail item\n");
            }
        }
    }
}

void read_accelerometer() {
    while (true) {
        int16_t acc_xyz_raw[3];

        
        if (get_acc_data_raw(i2c, acc_xyz_raw) != 0) {
            printf("Failed to read accelerometer raw data!\n");
        }
        /*
        else {
            printf("\nRaw accelerometer data: x = %d, y = %d, z = %d\n",
            acc_xyz_raw[0], acc_xyz_raw[1], acc_xyz_raw[2]);
        }
        */


        float sensivity = 0.0f;

        if (get_acc_sensitivity(i2c, &sensivity) != 0) {
            printf("Failed to read accelerometer sensivity!\n");
        }
        /*
        else {
            printf("Accelerometer sensivity is %.3f mg/LSb\n", sensivity);
        }
        */


        float acc_xyz_g[3];

        if (get_acc_data_g(i2c, acc_xyz_g) != 0) {
            printf("Failed to read accelerometer data!\n");
        }
        /*
        else {
            printf("Accelerometer data: x = %.2fg, y = %.2fg, z = %0.2fg\n",
            acc_xyz_g[0], acc_xyz_g[1], acc_xyz_g[2]);
        }
        */


        AccelerometerData *mail = mail_box.try_alloc();

        // *NOTE* It is very important to check if you actually got a mail item
        if (mail != nullptr) {
            // Construct mail with some fake data
            mail->x = acc_xyz_g[0];
            mail->y = acc_xyz_g[1];
            mail->z = acc_xyz_g[2];

            // Add mail to queue and normally wise to check that everything is OK, but
            // skipped since the API description in file Mail.h carries a note stating
            // that this function will return void in the future
            mail_box.put(mail);
        }
        else {
            printf("Failed to allocate mail item\n");
        }
        
        ThisThread::sleep_for(200ms);
    }
}


int read_reg(I2C &i2c, const char *reg, int len, char *buf) {
    if (i2c.write(LSM6DSL_ADDRESS, reg, 1) != 0)
        return -1;  

    if (i2c.read(LSM6DSL_ADDRESS, buf, len) != 0)
        return -1;

    return 0; // Ok
}

int get_acc_data_raw(I2C &i2c, int16_t *xyz_raw) {
  char data[6];

  if (read_reg(i2c, &OUTX_L_XL, sizeof(data), data) != 0) {
    return -1;
  }

  // Move MSB 8 bits left and add LSB
  xyz_raw[0] = ((((int16_t)data[1]) << 8) | (int16_t)data[0]);
  xyz_raw[1] = ((((int16_t)data[3]) << 8) | (int16_t)data[2]);
  xyz_raw[2] = ((((int16_t)data[5]) << 8) | (int16_t)data[4]);

  return 0; // Ok
}

int get_acc_sensitivity(I2C &i2c, float *sens) {
  char data;

  if (read_reg(i2c, &CTRL1_XL, sizeof(data), &data) != 0) {
    return -1;
  }

    *sens = (float)ACC_SENSIVITY_FS_2G;
    // Set all bits except FS_MASK to 0 and set sensivity based on full-scale
    // range


  return 0; // Ok
}

int get_acc_data_g(I2C &i2c, float *xyz_g) {
  int16_t raw[3]; // Raw values of x, y and z axis

    if (get_acc_data_raw(i2c, raw) != 0) {
        return -1;
    }

  float sensivity; // In milli g

  if (get_acc_sensitivity(i2c, &sensivity) != 0) {
    return -1;
  }

  xyz_g[0] = (raw[0] * sensivity) / 1000.0f;
  xyz_g[1] = (raw[1] * sensivity) / 1000.0f;
  xyz_g[2] = (raw[2] * sensivity) / 1000.0f;

  return 0; // Ok
}
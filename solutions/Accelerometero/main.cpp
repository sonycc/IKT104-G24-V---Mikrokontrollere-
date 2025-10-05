
#include "mbed.h"

#define I2C2_SDA PB_11
#define I2C2_SCL PB_10
#define LSM6DSL_ADDRESS 0xD4

const char WHO_AM_I = 0x0F;  // Read value is fixed at 0x6A
const char CTRL1_XL = 0x10;  // Linear acceleration sensor control register 1
const char OUTX_L_XL = 0x28; // X-axis LSB
#define ODR_104_HZ 0x40 // Power-on and 104 Hz output data rate
#define ODR_MASK 0xF0   // Mask for b7-b4
#define FS_PLUS_MINUS_2G 0x00  // Plus/minus 2G
#define FS_MASK 0x0C           // Mask for b3-b2

#define ACC_SENSIVITY_FS_2G 0.061

// Declare some helper functions
int read_reg(I2C &i2c, const char *reg, int len, char *buf);
int get_acc_data_raw(I2C &i2c, int16_t *xyz_raw);
int get_acc_sensitivity(I2C &i2c, float *sens);
int get_acc_data_g(I2C &i2c, float *xyz_g);

int main() {

  // Create the I2C instance, can be used for all devices on I2C2
  I2C i2c(I2C2_SDA, I2C2_SCL);

  // Request the WHO_AM_I register
  i2c.write(LSM6DSL_ADDRESS, &WHO_AM_I, 1);

  // Read the response
  char id = 0x00;
  i2c.read(LSM6DSL_ADDRESS, &id, 1);

  // Response should be 0x6A.
  // Refer to LSM6DSL datasheet section 9.12
  printf("Who am I register value: 0x%02X (expected value is 0x6A)\n", id);

  // Configure accelerometer output data rate and select full-scale range.
  // Refer to LSM6DSL datasheet section 9.13
  const char ODR_XL_FS_XL[] = {CTRL1_XL, (ODR_104_HZ | FS_PLUS_MINUS_2G)};

  i2c.write(LSM6DSL_ADDRESS, ODR_XL_FS_XL, 2);

  while (true) {
    int16_t acc_xyz_raw[3];

    if (get_acc_data_raw(i2c, acc_xyz_raw) != 0) {
      printf("Failed to read accelerometer raw data!\n");
    } else {
      printf("\nRaw accelerometer data: x = %d, y = %d, z = %d\n",
             acc_xyz_raw[0], acc_xyz_raw[1], acc_xyz_raw[2]);
    }

    float sensivity = 0.0f;

    if (get_acc_sensitivity(i2c, &sensivity) != 0) {
      printf("Failed to read accelerometer sensivity!\n");
    } else {
      printf("Accelerometer sensivity is %.3f mg/LSb\n", sensivity);
    }

    float acc_xyz_g[3];

    if (get_acc_data_g(i2c, acc_xyz_g) != 0) {
      printf("Failed to read accelerometer data!\n");
    } else {
      printf("Accelerometer data: x = %.2fg, y = %.2fg, z = %0.2fg\n",
             acc_xyz_g[0], acc_xyz_g[1], acc_xyz_g[2]);
    }

    ThisThread::sleep_for(1s);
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

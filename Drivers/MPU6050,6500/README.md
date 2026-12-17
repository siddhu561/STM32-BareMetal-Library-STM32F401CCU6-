# MPU-6050 / MPU-6500 Driver

Six-axis IMU driver for STM32F401CCU6. It uses I2C3 to read raw acceleration, angular velocity, and temperature. `MPU_Angle_Accel()` computes roll and pitch from acceleration.

<img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f1/GY-521_MPU-6050_Module_3_Axis_Gyroscope_%2B_Accelerometer_0487.jpg/500px-GY-521_MPU-6050_Module_3_Axis_Gyroscope_%2B_Accelerometer_0487.jpg" alt="GY-521 MPU-6050 breakout board" width="260">

*GY-521 photo: [Nevit Dilmen](https://commons.wikimedia.org/wiki/File:GY-521_MPU-6050_Module_3_Axis_Gyroscope_%2B_Accelerometer_0487.jpg), [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).*

## Wiring

| STM32F401CCU6 | MPU module |
|---|---|
| PA8 (I2C3 SCL, AF4) | SCL |
| PB4 (I2C3 SDA, AF9) | SDA |
| 3.3 V | VCC (check your board's rating) |
| GND | GND |
| GND | AD0 (7-bit I2C address `0x68`) |

SCL and SDA need pull-ups to 3.3 V. `MPU_Init()` configures the pins and I2C3, wakes the sensor, and selects **±2 g / ±250 °/s**. Its I2C timing assumes **PCLK1 = 16 MHz** and **SCL = 100 kHz**; adjust the constants in [MPU6050.h](MPU6050.h) if your clock differs.

## Usage

Add [MPU6050.c](MPU6050.c) and `MPU6050.h` to your project, provide the I2C/GPIO headers, and link the C math library for `atan2f` and `sqrtf`.

```c
#include "MPU6050.h"

MPU_Init();
uint8_t id = MPU_Read(WHO_AM_I);      /* Expect 0x68 for MPU-6050 */
MPU_Raw accel = MPU_Accel_Read();
MPU_Raw gyro = MPU_Gyro_Read();
MPU_Raw temp = MPU_Temp_Read();
MPU_OUT tilt = MPU_Angle_Accel();

/* Cast the stored uint16_t fields to signed before conversion. */
float ax_g = (float)(int16_t)accel.x / 16384.0f;
float gx_dps = (float)(int16_t)gyro.x / 131.0f;
float temp_c = (float)(int16_t)temp.x / 340.0f + 36.53f; /* MPU-6050 */
float roll_deg = tilt.Roll;
float pitch_deg = tilt.Pitch;
```

`MPU_Temp_Read()` currently copies the same temperature value into `x`, `y`, and `z`. Separate single-byte reads can straddle a sensor update, so synchronize or use a burst read when consistent multi-axis samples matter.

## Formulas

```text
raw16       = (high_byte << 8) | low_byte
signed_raw  = (int16_t)raw16
accel_g     = signed_raw / accel_sensitivity
accel_m_s2  = accel_g × 9.80665
gyro_deg_s  = signed_raw / gyro_sensitivity
gyro_rad_s  = gyro_deg_s × π / 180
```

| Accelerometer range | LSB/g | Gyroscope range | LSB/(°/s) |
|---|---:|---|---:|
| ±2 g (current) | 16384 | ±250 °/s (current) | 131 |
| ±4 g | 8192 | ±500 °/s | 65.5 |
| ±8 g | 4096 | ±1000 °/s | 32.8 |
| ±16 g | 2048 | ±2000 °/s | 16.4 |

When selecting another range in `ACCEL_CONFIG` or `GYRO_CONFIG`, use its corresponding divisor.

```text
MPU-6050 temperature (°C) = signed_temp / 340 + 36.53
MPU-6500 temperature (°C) = signed_temp / 333.87 + 21
roll (°)  = atan2(ay, az) × 180 / π
pitch (°) = atan2(-ax, sqrt(ay² + az²)) × 180 / π
gyro angle change (°) = gyro_deg_s × sample_interval_s
```

Accelerometer roll/pitch estimates assume gravity dominates linear acceleration. The current driver has no gyro integration, temperature conversion function, or MPU-6500 identification check; use the appropriate formula for your actual sensor.

**References:** [MPU-6050 register map](../../Refrence%20Docs/RM-MPU-6000A.pdf) · [MPU-6500 product specification](https://product.tdk.com/system/files/dam/doc/product/sensor/mortion-inertial/imu/data_sheet/mpu-6500-datasheet2.pdf)

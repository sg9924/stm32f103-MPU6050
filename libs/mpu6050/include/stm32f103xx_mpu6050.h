#ifndef INC_STM32F103XX_MPU6050_H
#define INC_STM32F103XX_MPU6050_H

#include<stdint.h>


//Register Addresses
#define CONFIG                             0x1A
#define GYRO_CONFIG                        0x1B
#define ACCEL_CONFIG                       0x1C

#define ACCEL_OUT_START                    0x3B
#define ACCEL_XOUT_H                       0x3B
#define ACCEL_XOUT_L                       0x3C
#define ACCEL_YOUT_H                       0x3D
#define ACCEL_YOUT_L                       0x3E
#define ACCEL_ZOUT_H                       0x3F
#define ACCEL_ZOUT_L                       0x40

#define PWR_MGMT_1                         0x6B
#define PWR_MGMT_2                         0x6C

#define WHO_AM_I                           0x75



//Register Bit Field Definitions
/*
CONFIG
DLPF: Configures the DLPF Setting
0 = 260 Hz, 0 ms / 256 Hz, 0.98 ms, 8 kHz
1 = 184 Hz, 2.0 ms / 188 Hz, 1.9 ms, 1 kHz
2 = 94 Hz, 3.0 ms / 98 Hz, 2.8 1 ms, kHz
3 = 44 Hz, 4.9 ms / 42 Hz, 4.8 1 ms, kHz
4 = 21 Hz, 8.5 ms / 20 Hz, 8.3 1 ms, kHz
5 = 10 Hz, 13.8 ms / 10 Hz, 13.4 ms, 1 kHz
6 = 5 Hz, 19.0 ms / 5 Hz, 18.6 1 ms, kHz
7 = RESERVED / RESERVED, 8 kHz

EXT_SYNC: Configures FSYNC Pin Sampling
0 = Input disabled
1 = TEMP_OUT_L[0]
2 = GYRO_XOUT_L[0]
3 = GYRO_YOUT_L[0]
4 = GYRO_ZOUT_L[0]
5 = ACCEL_XOUT_L[0]
6 = ACCEL_YOUT_L[0]
7 = ACCEL_ZOUT_L[0]
*/
#define CONFIG_DLPF_CONFIG                 0x0    //3 bits long
#define CONFIG_EXT_SYNC_SET                0x3    //4 bits long






#define MPU6050_DEVICE_ADDR                0x68


#define CALIB_SAMPLES                      500
#define SAMPLE_DELAY_MS                    10


void    MPU6050_Init(void);
uint8_t MPU6050_ReadByte(uint8_t reg_addr);
void    MPU6050_WriteByte(uint8_t reg_addr, uint8_t data);
uint8_t MPU6050_Check(void);
uint8_t MPU6050_Verify_Wakeup(void);

//Acceleration
uint16_t MPU6050_Read_AccelX(void);
uint16_t MPU6050_Read_AccelY(void);
uint16_t MPU6050_Read_AccelZ(void);
void     MPU6050_ReadAccel(int16_t *ax, int16_t *ay, int16_t *az);
void     MPU6050_Calibrate(void);


#endif
#include"stm32f103xx_mpu6050.h"
#include"stm32f103xx_i2c.h"
#include"stm32f103xx_systick.h"


static GPIO_Handle G1;
static I2C_Handle  I1;
float       off_x, off_y, off_z;     //resting offset values for calibration


static void I2C1_Start(void)
{
    I2C1_START();
    I2C1_WAIT_SB();
}

static void I2C1_Write(uint8_t data)
{
    I2C1_WAIT_TXE();
    I2C1_DR_WRITE(data);
}

static uint8_t I2C1_Read(void)
{
    I2C1_WAIT_RXNE();
    return I2C1_DR_READ();
}

static void I2C1_Address(uint8_t addr)
{
    I2C1_DR_WRITE(addr);
    I2C1_WAIT_ADDR();
    I2C1_CLEAR_ADDR();
}



//Initialize MPU6050
void MPU6050_Init(void)
{
    //Initialize I2C1
    //standard speed: 100 kHz
    //7 bit addressing
    //FM Duty Cycle: 50%
    I2C_Configure(&I1, I2C_ACK_DEFAULT, I2C_MODE_MASTER, I2C_MODE_TYPE_STD, I2C_SCL_SPEED_STD, I2C_FM_DUTY_2, I2C_ADDR_7BIT, MPU6050_DEVICE_ADDR);
    I2C_init(&I1, &G1, I2C1);

    //INitialize MPU6050 through I2C messages
    I2C1_Start();
    //MPU6050 Device Addr: 0x68 + Write flag (0)
    I2C1_Address((MPU6050_DEVICE_ADDR << 1) & (0xFE));
    I2C1_Write(PWR_MGMT_1);   //Power management 1 reg
    I2C1_Write(0x00);         //Wake up from sleep (set to 0)
    I2C1_WAIT_BTF();
    I2C1_STOP();

    I2C1_Start();
    I2C1_Address((MPU6050_DEVICE_ADDR << 1) & (0xFE));
    I2C1_Write(CONFIG); 
    I2C1_Write(0x03);         //Set DLPF to 42/44Hz
    I2C1_STOP();
}



//Read a byte from a MPU6050 Register
uint8_t MPU6050_ReadByte(uint8_t reg_addr)
{
    uint8_t data;

    I2C_Master_Send(&I1, &reg_addr, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_ENABLE);
    I2C_Master_Receive(&I1, &data, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);

    return data;
}



//Write a byte to a MPU6050 Register
void MPU6050_WriteByte(uint8_t reg_addr, uint8_t data)
{
    uint8_t buf[2];

    buf[0] = reg_addr;
    buf[1] = data;

    I2C_Master_Send(&I1, buf, 2, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);
}



//Check if the MPU6050 chip is the coreect chip
uint8_t MPU6050_Check(void)
{    
    return (MPU6050_ReadByte(0x75) == MPU6050_DEVICE_ADDR); // Should return 0x68
}



//Verify if MPU6050 has wokenup
uint8_t MPU6050_Verify_Wakeup(void)
{
    uint8_t config_val;

    //Attempt to Wake Up
    I2C1_Start();
    I2C1_Address((MPU6050_DEVICE_ADDR << 1) & (0xFE));      //Device Address + Write
    I2C1_Write(PWR_MGMT_1);  //Power Management Register
    I2C1_Write(0x00);        //Wake value
    I2C1_WAIT_BTF();
    I2C1_STOP();

    //Small delay of 1ms
    Systick_delay(1);

    //get the config value
    config_val = MPU6050_ReadByte(PWR_MGMT_1);

    //Verification Logic
    //If bit 6 is still 1 (0x40), the chip is still sleeping.
    if (config_val == 0x00)
        return 1; //SUCCESS: Sensor is awake
    else
        return 0; //FAILURE: Sensor is still sleeping
}



//Read Accelration fo each Axis
//Sending High byte register addr and read 2 bytes: high first, then l
uint16_t MPU6050_Read_AccelX(void)
{
    uint8_t value[2] = {0,0};
    I2C_Master_Send(&I1, (uint8_t*)ACCEL_XOUT_H, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_ENABLE);
    I2C_Master_Receive(&I1, value, 2, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);
    return (uint16_t)(value[0]<<8 | value[1]);
}


uint16_t MPU6050_Read_AccelY(void)
{
    uint8_t value[2] = {0,0};
    I2C_Master_Send(&I1, (uint8_t*)ACCEL_YOUT_H, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_ENABLE);
    I2C_Master_Receive(&I1, value, 2, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);
    return (uint16_t)(value[0]<<8 | value[1]);
}


uint16_t MPU6050_Read_AccelZ(void)
{
    uint8_t value[2] = {0,0};
    I2C_Master_Send(&I1, (uint8_t*)ACCEL_ZOUT_H, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_ENABLE);
    I2C_Master_Receive(&I1, value, 2, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);
    return (uint16_t)(value[0]<<8 | value[1]);
}



//Read All Acceleration Values in one I2C Transaction
void MPU6050_ReadAccel(int16_t *ax, int16_t *ay, int16_t *az)
{
    uint8_t raw[6];
    uint8_t addr   = ACCEL_OUT_START;

    I2C_Master_Send(&I1, &addr, 1, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_ENABLE);
    I2C_Master_Receive(&I1, raw, 6, MPU6050_DEVICE_ADDR, I2C_REPEAT_START_DISABLE);

    *ax = (int16_t)((raw[0] << 8) | raw[1]);
    *ay = (int16_t)((raw[2] << 8) | raw[3]);
    *az = (int16_t)((raw[4] << 8) | raw[5]);
}



void MPU6050_Calibrate(void)
{
    int32_t sum_x = 0, sum_y = 0, sum_z = 0;
    int16_t ax, ay, az;

    for (uint16_t i = 0; i < CALIB_SAMPLES; i++)
    {
        MPU6050_ReadAccel(&ax, &ay, &az);

        sum_x += ax;
        sum_y += ay;
        sum_z += az;

        Systick_delay(5);
    }

    off_x = (float)sum_x / CALIB_SAMPLES;
    off_y = (float)sum_y / CALIB_SAMPLES;
    off_z = (float)sum_z / CALIB_SAMPLES;
}
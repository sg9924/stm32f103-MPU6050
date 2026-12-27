#include"stm32f103xx_init.h"
#include"stm32f103xx_systick.h"
#include"log.h"
#include"stm32f103xx_mpu6050.h"

int main()
{
    board_init();
    MPU6050_Init();

    if(MPU6050_Check())
    {
        logINFO("MPU6050 successfully initialized");
    }
    else
    {
        logINFO("MPU6050 NOT successfully initialized...");
        while(1);
    }

    if (!MPU6050_Verify_Wakeup())
    {
        logINFO("MPU6050 has NOT woken up...");
        while(1); 
    }

    //Set accelerometer range to +/- 2g
    MPU6050_WriteByte(ACCEL_CONFIG, 0);
    logINFO("ACCEL Config value: %d", MPU6050_ReadByte(ACCEL_CONFIG));

    while(1)
    {
        int16_t ax, ay, az;

        MPU6050_ReadAccel(&ax, &ay, &az);
        logINFO("Acceleration (Raw): X: %d, Y: %d, Z: %d", ax, ay, az);
        Systick_delay(1000);
    }
    return 0;
}
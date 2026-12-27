#include"stm32f103xx_init.h"
#include"stm32f103xx_systick.h"
#include"log.h"
#include"stm32f103xx_mpu6050.h"

extern float off_x, off_y, off_z;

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

    //Calibration
    logWARN("Keep the board still, Starting Calibration...");
    MPU6050_Calibrate();
    logINFO("Calibration Complete");
    logINFO("Offset Values (Raw) at Rest: x: %f, Y: %f, Z: %f", off_x, off_y, off_z);
    logINFO("Offset Values (g) at Rest: x: %f, Y: %f, Z: %f", off_x/16384.0f, off_y/16384.0f, off_z/16384.0f);

    while(1)
    {
        int16_t ax, ay, az;

        MPU6050_ReadAccel(&ax, &ay, &az);
        logINFO("Acceleration (Raw): X: %d, Y: %d, Z: %d", ax, ay, az);
        Systick_delay(1000);
    }
}
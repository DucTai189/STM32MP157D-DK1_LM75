#include "LM75.h"

#define LM75_ADDR       (0x48 << 1)  // Default address is 0x48, shifted left is 0x90
#define LM75_TEMP_REG   0x00         // The register that holds the temperature

float Read_LM75_Temp(I2C_HandleTypeDef *hi2c)
{
    uint8_t buffer[2]; // Array to hold the 2 bytes the sensor sends back
    float temperature = -255.0f; // Default error value
	int16_t raw_temp;
	HAL_StatusTypeDef status = HAL_ERROR;

    //Read 2 bytes from Register 0x00
	//Select timeout as datasheet
    status = HAL_I2C_Mem_Read(hi2c, LM75_ADDR, LM75_TEMP_REG, I2C_MEMADD_SIZE_8BIT, buffer, 2, 325);

    if (status == HAL_OK)
    {
        // buffer[0] is the MSB (Most Significant Byte)
        // buffer[1] is the LSB (Least Significant Byte)
        raw_temp = (buffer[0] << 8) | buffer[1];

        // The standard LM75 has 9-bit resolution, left-justified.
        // We shift right by 7 to push the 9 bits down to the bottom where they belong.
        raw_temp = raw_temp >> 7;

        // 3. Multiply by 0.5 (Each bit represents 0.5 degrees Celsius)
        temperature = (float)raw_temp * 0.5f;
    }
    else
    {
        // Do nothing
    }

    return temperature;
}

#ifndef __LM75_H__
#define __LM75_H__

#include "stm32mp1xx_hal.h"


float Read_LM75_Temp(I2C_HandleTypeDef *hi2c);
#endif
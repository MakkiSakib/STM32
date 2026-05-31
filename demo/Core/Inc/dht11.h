#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f1xx_hal.h"

// Change these according to your pin setup
#define DHT11_PORT GPIOB
#define DHT11_PIN  GPIO_PIN_9

uint8_t DHT11_Start(void);
uint8_t DHT11_Read(void);

#endif

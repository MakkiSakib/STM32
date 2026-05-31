#include "dht11.h"

extern TIM_HandleTypeDef htim1;  // using TIM1 for microsecond delay

static void delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim1, 0);
    while (__HAL_TIM_GET_COUNTER(&htim1) < us);
}

uint8_t DHT11_Start(void)
{
    uint8_t response = 0;

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Set pin as output
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);

    // Pull pin low for at least 18ms
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);

    // Pull pin high for 20–40us
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    delay_us(30);

    // Set pin as input
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);

    delay_us(40);

    if (!HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN))
    {
        delay_us(80);
        if (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN)) response = 1;
        delay_us(40);
    }

    return response;
}

uint8_t DHT11_Read(void)
{
    uint8_t i, j;
    uint8_t data = 0;

    for (j = 0; j < 8; j++)
    {
        // Wait for the pin to go high
        while (!HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN));

        delay_us(40);

        if (!HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN))
            data &= ~(1 << (7 - j));  // write 0
        else
        {
            data |= (1 << (7 - j));   // write 1
            while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN)); // wait for pin low
        }
    }

    return data;
}

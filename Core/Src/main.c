// main.c

#include "stm32f4xx_hal.h"
#include "main.h"
#include<string.h>

void SystemClockConfig(void);
void UART2_Init(void);
void Error_handler(void);

uint8_t convert_to_upper(uint8_t data);


UART_HandleTypeDef huart2;

char *user_data = "The application is running\r\n";

int main(void)
{
    HAL_Init();
    SystemClockConfig();
    UART2_Init();

    uint16_t len_of_data = strlen(user_data);
    HAL_UART_Transmit(&huart2, (uint8_t*)user_data, len_of_data, HAL_MAX_DELAY);

    uint8_t rcv_data;
    uint8_t data_buffer[100];
    uint32_t count = 0;

    while(1)
    {
        HAL_UART_Receive(&huart2, &rcv_data, 1, HAL_MAX_DELAY);

        if ((rcv_data != '\r') && (rcv_data != '\n'))
        {
            if (count < sizeof(data_buffer) - 1U)
            {
                data_buffer[count++] = convert_to_upper(rcv_data);
            }
        }
        else
        {
            uint8_t new_line[] = "\r\n";

            data_buffer[count] = '\0';
            HAL_UART_Transmit(&huart2, data_buffer, count, HAL_MAX_DELAY);
            HAL_UART_Transmit(&huart2, new_line, sizeof(new_line) - 1U, HAL_MAX_DELAY);
            count = 0;
        }
    }
}

void SystemClockConfig(void)
{
    
}

void UART2_Init()
{
    huart2.Instance                     =    USART2;
    huart2.Init.BaudRate                =    115200;
    huart2.Init.WordLength              =    UART_WORDLENGTH_8B;
    huart2.Init.StopBits                =    UART_STOPBITS_1;
    huart2.Init.Parity                  =    UART_PARITY_NONE;
    huart2.Init.HwFlowCtl               =    UART_HWCONTROL_NONE;
    huart2.Init.Mode                    =    UART_MODE_TX_RX;

    if (HAL_OK != HAL_UART_Init(&huart2))
    {
        //There is a problem
        Error_handler();
    }
}

void Error_handler(void)
{
    while(1);
}

uint8_t convert_to_upper(uint8_t data)
{
    if ((data >= 'a') && (data <= 'z'))
    {
        data = data - ('a' - 'A');
    }
    return data;
}

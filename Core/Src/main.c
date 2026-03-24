// main.c

#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

void UART2_Init(void);
void Error_handler(void);

uint8_t convert_to_upper(uint8_t data);


UART_HandleTypeDef huart2;

char *user_data = "The application is running\r\n";

uint8_t data_buffer[100];
uint32_t count = 0;
uint8_t recv_data;
char msg[100];

bool reception_complete = false;

int main(void)
{
	HAL_Init();
	UART2_Init();

	RCC_OscInitTypeDef osc_init = {0};
	RCC_ClkInitTypeDef clk_init = {0};

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_CR_HSEON;
	// osc_init.HSIState = RCC_HSI_OFF;

	if (HAL_OK != HAL_RCC_OscConfig(&osc_init))
	{
		Error_handler();
	}

	clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
	clk_init.AHBCLKDivider = RCC_SYSCLK_DIV2;
	clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
	clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_OK != HAL_RCC_ClockConfig(&clk_init, FLASH_ACR_LATENCY_0WS))
	{
		Error_handler();
	}

	__HAL_RCC_HSI_DISABLE();

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
	UART2_Init();

	memset(msg,0,sizeof(msg));
	sprintf(msg, "SYSCLK : %luHz\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg,0,sizeof(msg));
	sprintf(msg, "HCLK : %luHz\r\n", HAL_RCC_GetHCLKFreq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY); 

	memset(msg,0,sizeof(msg));
	sprintf(msg, "PCLK1 : %luHz\r\n", HAL_RCC_GetPCLK1Freq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY); 

	memset(msg,0,sizeof(msg));
	sprintf(msg, "PCLK2 : %luHz\r\n", HAL_RCC_GetPCLK2Freq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);  


	while(1) ;
	// uint8_t rcv_data;
	// uint8_t data_buffer[100];
	// uint32_t count = 0;

	// while(1)
	// {
	//     HAL_UART_Receive(&huart2, &rcv_data, 1, HAL_MAX_DELAY);

	//     if ((rcv_data != '\r') && (rcv_data != '\n'))
	//     {
	//         if (count < sizeof(data_buffer) - 1U)
	//         {
	//             data_buffer[count++] = convert_to_upper(rcv_data);
	//         }
	//     }
	//     else
	//     {
	//         uint8_t new_line[] = "\r\n";

	//         data_buffer[count] = '\0';
	//         HAL_UART_Transmit(&huart2, data_buffer, count, HAL_MAX_DELAY);
	//         HAL_UART_Transmit(&huart2, new_line, sizeof(new_line) - 1U, HAL_MAX_DELAY);
	//         count = 0;
	//     }
	// }

	return 0;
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
	while(1) ;
}
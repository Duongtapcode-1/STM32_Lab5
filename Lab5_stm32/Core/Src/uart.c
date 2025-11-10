/*
 * uart.c
 *
 *  Created on: Nov 7, 2025
 *      Author: Duong Nguyen
 */

#include "uart.h"
#include "string.h"
#include "stdio.h"
#include "parser.h"

uint32_t ADC_value = 0;
int timer3s_counter = 0;
void uart_communication_fsm(){
	switch(uartState){
	case UART_IDLE:
		if(isRST){
			HAL_ADC_Start(&hadc1);
			if(HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK){
				ADC_value = HAL_ADC_GetValue(&hadc1);
			}
			HAL_ADC_Stop(&hadc1);

			HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 100);

			sprintf(response, "!ADC=%lu#\r\n", ADC_value);
			HAL_UART_Transmit(&huart2, (uint8_t*)response, strlen(response),  100);
			uartState = UART_WAIT_OK;
			timer3s_counter = TIME_FOR_3S / TIMER_CYCLE;
			isRST = 0;
		}
		break;

	case UART_WAIT_OK:
		if(isOK){
			uartState = UART_END;
			isOK = 0;
		}
		else if(timer3s_counter <= 0){
			HAL_UART_Transmit(&huart2, (uint8_t *)response, strlen(response), 100);
			timer3s_counter =TIME_FOR_3S/TIMER_CYCLE;
		}
		break;

	case UART_END:
		uartState = UART_IDLE;
		break;

	default:
		uartState =UART_IDLE;
		break;
	}
}

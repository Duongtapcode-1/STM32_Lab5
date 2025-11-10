/*
 * global.h
 *
 *  Created on: Nov 8, 2025
 *      Author: Duong Nguyen
 */
#include "main.h"

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#define MAX_BUFFER_SIZE     30
#define RESPONSE_LENGTH     50
#define TIMER_CYCLE         10
#define TIME_FOR_3S         3000

// UART FSM states
enum UART_STATE {UART_IDLE, UART_WAIT_OK, UART_END};

// Command parser states
enum CMD_STATE {CMD_IDLE, CMD_EXCLAMATION, CMD_R, CMD_S, CMD_T, CMD_O, CMD_K};

extern enum UART_STATE uartState;
extern enum CMD_STATE  cmdState;

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

extern uint32_t ADC_value;
extern char response[RESPONSE_LENGTH];

extern uint8_t parser_reader_index;

extern int isRST;
extern int isOK;

extern int timer3s_counter;

#endif /* INC_GLOBAL_H_ */

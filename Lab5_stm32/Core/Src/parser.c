/*
 * parser.c
 *
 * Created on: Nov 7, 2025
 * Author: Duong Nguyen
 */
#include "parser.h"
#include "global.h"
#include "string.h"

void command_parser_fsm(){

	while(parser_reader_index != index_buffer) {

		uint8_t c = buffer[parser_reader_index];

		parser_reader_index++;
		if(parser_reader_index == MAX_BUFFER_SIZE) {
			parser_reader_index = 0;
		}

		switch(cmdState){
		case CMD_IDLE:
			if ( c == '!') cmdState = CMD_EXCLAMATION;
			else {
		        HAL_UART_Transmit(&huart2, (uint8_t*)"Invalid command#\r\n", 19, 100);
				cmdState = CMD_IDLE;
			}
			break;

		case CMD_EXCLAMATION:
				if(c == 'R') cmdState = CMD_R;
				else if(c == 'O') cmdState = CMD_O;
				else cmdState = CMD_IDLE;
				break;
		//deal with !RST#
		case CMD_R:
			if(c == 'S') cmdState = CMD_S;
			else cmdState = CMD_IDLE;
			break;

		case CMD_S:
			if(c == 'T') cmdState = CMD_T;
			else cmdState = CMD_IDLE;
			break;

		case CMD_T:
			if(c == '#') {
				isRST = 1;
				isOK = 0;
				cmdState = CMD_IDLE;
			}
			else cmdState = CMD_IDLE;
			break;
		//deal with !OK#
		case CMD_O:
			if(c == 'K') cmdState = CMD_K;
			else cmdState = CMD_IDLE;
			break;

		case CMD_K:
			if(c == '#'){
				isRST = 0;
				isOK = 1;
				cmdState = CMD_IDLE;
			}
			else cmdState = CMD_IDLE;
			break;

		default:
			cmdState = CMD_IDLE;
			break;
		}
	}
}

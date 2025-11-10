/*
 * parser.h
 *
 *  Created on: Nov 7, 2025
 *      Author: Duong Nguyen
 */

#ifndef INC_PARSER_H_
#define INC_PARSER_H_

#include "main.h"
#include "global.h"
#define MAX_BUFFER_SIZE 30
extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer ;
extern uint8_t cmd_buffer_flag ;


void command_parser_fsm();


#endif /* INC_PARSER_H_ */

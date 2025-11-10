/*
 * software_timer.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Duong Nguyen
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

extern int timer1_flag;
extern int timer1_counter;


void setTimer1(int duration);
void timerRun();
#endif /* INC_SOFTWARE_TIMER_H_ */

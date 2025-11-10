/*
 * software_timer.c
 *
 *  Created on: Nov 10, 2025
 *      Author: Duong Nguyen
 */
#include "software_timer.h"
#include "global.h"

int timer1_flag = 0;
int timer1_counter = 0;
void setTimer1(int duration){
	timer1_counter = duration/TIMER_CYCLE;
	timer1_flag = 0;
}

	void timerRun(){
    if(timer1_counter > 0){
        timer1_counter--;
        if(timer1_counter <= 0){
            timer1_flag = 1;
        }
    }
}

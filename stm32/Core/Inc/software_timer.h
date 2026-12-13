/*
 * software_timer.h
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define MAX_TIMERS  2   // 0: UART 3s timeout, 1: LED blink 500ms
#define TIMER_CYCLE 10  // 10ms per TIM2 interrupt

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration_ms);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */

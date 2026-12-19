#ifndef _DO_KEY_h
#define _DO_KEY_h

#include "stdint.h"

#define KEY_ST		1
#define KEY_SP		2
#define KEY_OPEN	3
#define KEY_P1		4
#define KEY_P2		5
#define KEY_P3		6
#define KEY_P4		7
#define KEY_P5		8

void stop_motor_only(void);
void start_motor_only(void);

extern void start(void);
extern void start2(void);
extern void stop(void);
extern void do_btn(void);	

#endif

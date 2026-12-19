#ifndef __LOCK_H
#define __LOCK_H

#include "system_define.h"

extern void lock_init(void);
extern void lock_open(void);
extern void lock_close(void);
extern void lock_signal_scan(void);
extern void lock_time_out(void);

#define KEY_FOOTREST		1

#endif

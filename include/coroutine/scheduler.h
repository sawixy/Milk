#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "goroutine.h"

extern void add_to_queue(Goroutine goroutine);
extern void yield();
extern void init_scheduler();

#endif // SCHEDULER_H

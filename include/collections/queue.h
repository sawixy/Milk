#ifndef QUEUE_H
#define QUEUE_H

#include "vec.h"

typedef struct _queue_chunk {
    void** data;
} _queue_chunk;

typedef struct queue {
    vec chunks;
    
} queue;

#endif

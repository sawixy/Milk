#ifndef QUEUE_H
#define QUEUE_H

#include "macro_vec.h"
#include <milk/collections/macro_vec.h>

typedef struct _queue_chunk {
    void** data;
} _queue_chunk;

DECLARE_VEC(_queue_chunk)

typedef struct queue {
    v_queue_chunk chunks;
    
} queue;

#endif

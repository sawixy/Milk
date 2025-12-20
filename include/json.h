#ifndef JSON_H
#define JSON_H

#include "aliases.h"
#include "collections/hashmap.h"
#include <stdbool.h>

typedef enum JSONtype {
    JSON_BLOCK,
    JSON_INTEGER,
    JSON_STRING,
	JSON_BOOLEAN,
    JSON_NULL,
    JSON_ARRAY
} JSONtype;

typedef struct JSONblock JSONblock;
typedef struct JSONvalue JSONvalue;

DECLARE_VEC(JSONvalue);

struct JSONvalue {
    JSONtype type;
    union {
        usize integer;
        JSONblock* block;
        bool boolean;
        str string;
        vJSONvalue array;
    } value;
};

DECLARE_HASHMAP(str, JSONvalue);

struct JSONblock {
    hm_str_JSONvalue values;
};


extern JSONblock parse(char* data);
extern void free_JSONvalue(JSONvalue* value);

#endif // JSON_H

#include <json.h>
#include <utils.h>
#include <string.h>
#include <stdlib.h>

DEFINE_POW(int);
DEFINE_HASHMAP(str, JSONvalue);
DEFINE_VEC(JSONvalue)

#define pointer *p

static JSONblock parse_block(char* data, int *p);
static JSONvalue parse_value(char* data, int *p);

static JSONvalue parse_value(char* data, int *p) {
    JSONvalue value;
    size_t len = strlen(data);
    
    /* Boolean */
    if (pointer + 5 <= len && !strncmp(data+pointer, "false", 5)) {
        value.type = JSON_BOOLEAN;
        value.value.boolean = false;
        pointer += 5;
    } else if (pointer + 4 <= len && !strncmp(data+pointer, "true", 4)) {
        value.type = JSON_BOOLEAN;
        value.value.boolean = true;
        pointer += 4;
    }

    /* String */
    else if (pointer < len && data[pointer] == '"') {
        value.type = JSON_STRING;
        pointer++;
        
        int len = 0;
        while (pointer + len < len && data[pointer+len] != '"') {
            len++;
        }
        
        if (pointer + len >= len) {
            value.value.string = strdup("");
            return value;
        }
        
        value.value.string = malloc(len + 1);
        strncpy(value.value.string, data+pointer, len);
        value.value.string[len] = '\0';
        pointer += len + 1;
    }

    /* Integer */
    else if (pointer < len && '0' <= data[pointer] && data[pointer] <= '9') {
        value.type = JSON_INTEGER;
        value.value.integer = 0;
        int i;
        for (i = 0; pointer + i < len && '0' <= data[pointer+i] && data[pointer+i] <= '9'; i++) {
            value.value.integer += pow_int(10, i) * (data[pointer+i] - '0');
        }
        pointer += i;
    }

    /* Block */
    else if (pointer < len && data[pointer] == '{') {
        value.type = JSON_BLOCK;
        value.value.block = (JSONblock*)malloc(sizeof(JSONblock));
        JSONblock block = parse_block(data, p);
        value.value.block->values = block.values;
    }

    else if (pointer < len && data[pointer] == '[') {
        value.type = JSON_ARRAY;
        value.value.array = vJSONvalue_new(0);
        // TODO
    }
    
    else if (pointer < len && data[pointer] == 'n') {
        if (pointer + 4 <= len && !strncmp(data+pointer, "null", 4)) {
            value.type = JSON_NULL;
            pointer += 4;
        }
    }

    return value;
}

static JSONblock parse_block(char* data, int *p) {
    JSONblock block;
    block.values = hm_str_JSONvalue_new(hm_str_hash, hm_str_cmp);
    
    size_t len = strlen(data);

    while (pointer < len && data[pointer] != '{') pointer++;
    if (pointer >= len) return block;
    
    pointer++;
    int end = 0;
    
    while (!end && pointer < len) {
        char* key;
        JSONvalue value;
        
        while (pointer < len && (data[pointer] == ' ' || data[pointer] == '\t' || data[pointer] == '\n')) pointer++;  // ← ДОБАВИЛ
        
        if (pointer >= len) break;
        
        // key parsing
        if (data[pointer] != '"') {
            // TODO: make error report
            break;
        } else {
            pointer++;
        }
        
        if (pointer >= len) break;
        
        int len = 0;
        while (pointer + len < len && data[pointer+len] != '"') len++;
        
        if (pointer + len >= len) break;
        
        key = malloc(len + 1);
        strncpy(key, data+pointer, len);
        key[len] = '\0';
        pointer += len + 1;
        
        if (pointer >= len) { free(key); break; }

        // value parsing
        while (pointer < len && data[pointer] != ':') pointer++;
        if (pointer >= len) { free(key); break; }
        
        pointer++;
        while (pointer < len && (data[pointer] == ' ' || data[pointer] == '\t' || data[pointer] == '\n')) pointer++;  // ← ДОБАВИЛ
        
        if (pointer >= len) { free(key); break; }

        value = parse_value(data, p);
        
        hm_str_JSONvalue_set(&block.values, key, value);
        free(key);
        
        while (pointer < len && (data[pointer] == ' ' || data[pointer] == '\t' || data[pointer] == '\n')) pointer++;  // ← ДОБАВИЛ
        
        if (pointer < len && data[pointer] == '}') {
            end = 1;
            pointer++;
        }
    }

    return block;
}

JSONblock parse(char *data) {
    int p = 0;
    return parse_block(data, &p);
}

void free_JSONvalue(JSONvalue* value) {
    if (!value) return;
    
    switch (value->type) {
        case JSON_STRING:
            free(value->value.string);
            break;
        case JSON_BLOCK:
            if (value->value.block) {
                free(value->value.block);
            }
            break;
        case JSON_ARRAY:
            vJSONvalue_free(&value->value.array);
            break;
        default:
            break;
    }
}

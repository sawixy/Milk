#pragma once

#include <stdlib.h>
#include <string.h>

typedef struct string {
    int len_bytes;
    int len_chars;
    char* data;
} string;

extern string string_new(char* text);
extern string string_concat(string s1, string s2);
extern void string_free(string* str);
extern int string_utf8_chars(const char* str, int byte_len);
extern char* string_raw(string* str);

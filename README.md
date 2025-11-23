# Milk C - Ergomatic C Library

## Overview
Milk is a lightweight, ergonomic C library that provides modern utilities while maintaining C's performance and simplicity.

## Features
- **Vector** - Dynamic arrays with type safety
- **Hash Map** - Key-value storage implementation  
- **Type Aliases** - Standardized type names (i32, u16, etc.)
- **Context Switching** - Coroutine support
- **Panic Function** - Error handling utilities
- **Logger** - Configurable logging system
- **DateTime** - Date and time manipulation
- **ANSI** - Terminal colors and styles
- **HTTP** - Parser and formatter

## Installation
```bash
git clone https://github.com/sawixy/milk
cd milk
make
sudo make install
```

## Usage
### Header files:
  - milk/collections/macro_vec.h
  - milk/collections/hashmap.h
  - milk/collections/vector.h
  - milk/log.h
  - milk/panic.h
  - milk/utils.h
  - milk/date.h
  - milk/anyfunc.h
  - milk/ansi.h
  - milk/context_switch.h
  - milk/aliases.h
  - milk/http.h

## Basic Example
```c
#include <milk/log.h>
#include <milk/time.h>
#include <milk/vec.h>
#include <milk/aliases.h>

DEFINE_VEC(i32)

int main(){
    LOG_INFO("Application started");
    LOG_INFO("Today is %s.", td_time());

    vi32 vec = vi32_new(10);
    vi32_set(&vec, 0, 10);

    if ((value = *vi32_get(&vec, 0) != NULL){
        LOG_OK("vec[0] = %d", value);
    } else {
        LOG_FATAL("Error!");
    }
}
```

## Milk is under MIT License (![LICENSE](LICENSE))

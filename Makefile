LIB = build/libmc.so
CC = clang
CFLAGS = -I./include -fPIC -Wall -Wextra -lcontext
LDFLAGS = -shared

SRC := $(shell find src -type f -name '*.c')
OBJ := $(patsubst src/%.c,obj/%.o,$(SRC))

.PHONY: all clean install

all: $(LIB)

$(LIB): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $^

obj/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf obj build

install:


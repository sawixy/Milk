LIB = build/libmc.so
CC = gcc
AS = clang
CFLAGS = -I./include -fPIC -Wall -Wextra -lcrypto
ASFLAGS = -f elf64
LDFLAGS = -shared -lcrypto

SRC_C := $(shell find src -type f -name '*.c')
SRC_ASM := $(shell find src -type f -name '*.S')
OBJ_C := $(patsubst src/%.c,obj/%.o,$(SRC_C))
OBJ_ASM := $(patsubst src/%.s,obj/%.o,$(SRC_ASM))
OBJ := $(OBJ_C) $(OBJ_ASM)

CFLAGS += $(shell pkg-config --cflags openssl)
LDFLAGS += $(shell pkg-config --libs openssl)

.PHONY: all clean install

all: $(LIB)

$(LIB): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $^

obj/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

obj/%.o: src/%.s
	@mkdir -p $(@D)
	$(AS) -x assembler $(ASFLAGS) -o $@ $<

clean:
	rm -rf obj build

install:
	sudo cp build/libmc.so /usr/local/lib/
	sudo ldconfig
	sudo mkdir -p /usr/include/modernc
	sudo cp public_include/*.h /usr/include/modernc/

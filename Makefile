# ============ MILK INFORMATION ============
VERSION = 0.1
NAME = milk
SONAME = 1
LIB = build/lib$(NAME).so.$(VERSION)

# ============ TOOLCHAIN ============
CC = gcc
AS = clang
CFLAGS = -I./include -fPIC -Wall -Wextra -lcrypto
ASFLAGS = -f elf64
LDFLAGS = -shared -lcrypto -Wl,-soname,lib$(NAME).so.$(SONAME)

# ============ SOURCES ============
SRC_C := $(shell find src -type f -name '*.c')
SRC_ASM := $(shell find src -type f -name '*.S')
OBJ_C := $(patsubst src/%.c,obj/%.o,$(SRC_C))
OBJ_ASM := $(patsubst src/%.s,obj/%.o,$(SRC_ASM))
OBJ := $(OBJ_C) $(OBJ_ASM)

.PHONY: all clean install

# ============ COMPILATION ============
$(LIB): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $^ -lcrypto

obj/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

obj/%.o: src/%.s
	@mkdir -p $(@D)
	$(AS) -x assembler $(ASFLAGS) -o $@ $<

all:
	make clean
	make
	make install

clean:
	rm -rf obj build

# ============ INSTALLATION ============
install:
	sudo mkdir -p /usr/include/$(NAME)
	sudo cp include/*.h /usr/include/$(NAME)/
	sudo cp build/libmilk.so.$(VERSION) /usr/local/lib/lib$(NAME).so.$(VERSION)
	sudo rm -rf /usr/local/lib/lib$(NAME).so
	sudo rm -rf /usr/local/lib/lib$(NAME).so.1
	sudo ln -s /usr/local/lib/lib$(NAME).so.$(VERSION) /usr/local/lib/lib$(NAME).so.$(SONAME)
	sudo ln -s /usr/local/lib/lib$(NAME).so.$(SONAME) /usr/local/lib/lib$(NAME).so
	sudo ldconfig

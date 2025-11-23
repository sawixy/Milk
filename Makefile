# ============ MILK INFORMATION ============
NAME = milk
MAJOR_VERSION = 0
MINOR_VERSION = 2
PATCH_VERSION = 0
VERSION = $(MAJOR_VERSION).$(MINOR_VERSION).$(PATCH_VERSION)
SONAME = lib$(NAME).so.$(MAJOR_VERSION)

# ============ PATHS ============
BUILD_DIR = build
OBJ_DIR = obj
INC_DIR = include
SRC_DIR = src
TEST_DIR = test
TEST_BUILD_DIR = $(TEST_DIR)/build

# ============ TOOLCHAIN ============
CC = gcc
CFLAGS = -I$(INC_DIR) -fPIC -Wall -Wextra -O2
LDFLAGS = -shared -Wl,-soname,$(SONAME)
LIBS = -lcrypto

# ============ SOURCES ============
C_SOURCES = \
    $(SRC_DIR)/date.c \
    $(SRC_DIR)/utils.c \
    $(SRC_DIR)/vector.c \
    $(SRC_DIR)/hashmap.c \
	$(SRC_DIR)/string.c \
	$(SRC_DIR)/http.c

ASM_SOURCES = \
    $(SRC_DIR)/context_switch/context_switch_x86_64.S

C_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(C_SOURCES))
ASM_OBJECTS = $(patsubst $(SRC_DIR)/%.S,$(OBJ_DIR)/%.o,$(ASM_SOURCES))
OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS)

HEADERS = \
    $(INC_DIR)/aliases.h \
    $(INC_DIR)/ansi.h \
    $(INC_DIR)/anyfunc.h \
    $(INC_DIR)/context_switch.h \
    $(INC_DIR)/date.h \
    $(INC_DIR)/log.h \
    $(INC_DIR)/panic.h \
    $(INC_DIR)/utils.h \
    $(INC_DIR)/collections/hashmap.h \
    $(INC_DIR)/collections/macro_vec.h \
    $(INC_DIR)/collections/vector.h \
	$(INC_DIR)/http.h \

# ============ TEST SOURCES ============
TEST_SOURCES = \
    $(TEST_DIR)/utils.c \
    $(TEST_DIR)/vec.c \
    $(TEST_DIR)/log.c \
    $(TEST_DIR)/hashmap.c \
	$(TEST_DIR)/http.c

TEST_TARGETS = $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%,$(TEST_SOURCES))

# ============ TARGETS ============
LIBRARY = $(BUILD_DIR)/lib$(NAME).so.$(VERSION)
STATIC_LIB = $(BUILD_DIR)/lib$(NAME).a

.PHONY: all clean install install-dev uninstall test debug release

# ============ COMPILATION RULES ============
all: release

release: CFLAGS += -O2 -DNDEBUG
release: $(LIBRARY)

debug: CFLAGS += -g -O0 -DDEBUG
debug: $(LIBRARY)

$(LIBRARY): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)
	@cd $(BUILD_DIR) && \
	ln -sf lib$(NAME).so.$(VERSION) lib$(NAME).so.$(MAJOR_VERSION) && \
	ln -sf lib$(NAME).so.$(MAJOR_VERSION) lib$(NAME).so
	@echo "Built library: $@"

$(STATIC_LIB): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(AR) rcs $@ $^
	@echo "Built static library: $@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.S
	@mkdir -p $(dir $@)
	$(CC) -c -o $@ $<

# ============ TEST RULES ============
test: $(LIBRARY) $(TEST_TARGETS)
	@echo "Running tests..."
	@for test in $(TEST_TARGETS); do \
		echo "Running $$test..."; \
		LD_LIBRARY_PATH=$(BUILD_DIR) $$test || exit 1; \
	done
	@echo "All tests passed!"

$(TEST_BUILD_DIR)/%: $(TEST_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $< -L$(BUILD_DIR) -l$(NAME) $(LIBS)

# ============ INSTALLATION ============
PREFIX = /usr/local
LIBDIR = $(PREFIX)/lib
INCLUDEDIR = $(PREFIX)/include/$(NAME)

install: $(LIBRARY)
	install -d $(DESTDIR)$(LIBDIR)
	install -m 755 $(LIBRARY) $(DESTDIR)$(LIBDIR)/
	
	cd $(DESTDIR)$(LIBDIR) && \
	ln -sf lib$(NAME).so.$(VERSION) lib$(NAME).so.$(MAJOR_VERSION) && \
	ln -sf lib$(NAME).so.$(MAJOR_VERSION) lib$(NAME).so
	
	install -d $(DESTDIR)$(INCLUDEDIR) $(DESTDIR)$(INCLUDEDIR)/collections
	install -m 644 $(INC_DIR)/*.h $(DESTDIR)$(INCLUDEDIR)/
	install -m 644 $(INC_DIR)/collections/*.h $(DESTDIR)$(INCLUDEDIR)/collections/
	install -m 644 $(INC_DIR)/net/*.h $(DESTDIR)$(INCLUDEDIR)/net/
	
	ldconfig || true
	@echo "Library $(NAME) version $(VERSION) installed successfully"

install-dev: install $(STATIC_LIB)
	install -m 644 $(STATIC_LIB) $(DESTDIR)$(LIBDIR)/
	@echo "Development files for $(NAME) installed successfully"

uninstall:
	rm -f $(DESTDIR)$(LIBDIR)/lib$(NAME).so*
	rm -f $(DESTDIR)$(LIBDIR)/lib$(NAME).a
	
	rm -rf $(DESTDIR)$(INCLUDEDIR)
	
	ldconfig || true
	@echo "Library $(NAME) uninstalled successfully"

# ============ UTILITIES ============
clean:
	rm -rf $(OBJ_DIR) $(BUILD_DIR) $(TEST_BUILD_DIR)

distclean: clean
	rm -f compile_commands.json

compile_commands.json:
	bear -- make

info:
	@echo "Library: $(NAME)"
	@echo "Version: $(VERSION)"
	@echo "SONAME: $(SONAME)"
	@echo "Sources: $(C_SOURCES) $(ASM_SOURCES)"
	@echo "Headers: $(HEADERS)"

check-install:
	@echo "Checking installation:"
	@ls -la $(LIBDIR)/lib$(NAME).so* 2>/dev/null || echo "Library not installed"
	@ldconfig -p | grep $(NAME) || echo "Not found in ldconfig cache"

# ============ DEPENDENCIES ============
$(OBJ_DIR)/date.o: $(INC_DIR)/date.h $(INC_DIR)/utils.h
$(OBJ_DIR)/utils.o: $(INC_DIR)/utils.h $(INC_DIR)/ansi.h
$(OBJ_DIR)/vector.o: $(INC_DIR)/collections/vector.h $(INC_DIR)/panic.h
$(OBJ_DIR)/context_switch/context_switch_x86_64.o: $(INC_DIR)/context_switch.h
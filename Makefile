CC := clang
TARGET := build/app

SRC_DIR := src
INC_DIR := include
BUILD_DIR := build

CFLAGS := -std=c17 -O2 -Wall -Wextra -Werror -I$(INC_DIR)
DEPFLAGS := -MMD -MP
LDFLAGS :=
LDLIBS :=

SRCS := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)
JSONS    := $(OBJS:.o=.o.json)

.PHONY: all clean run

all: $(TARGET) compile_commands.json

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -MJ $@.json -c $< -o $@

compile_commands.json: $(OBJS)
	@{ echo '['; cat $(JSONS) | sed -e 's/"-Xclang", "[^"]*", //g' -e '$$ s/,$$//'; echo ']'; } > $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

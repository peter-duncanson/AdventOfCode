CC = gcc
CFLAGS = -Wall -Wextra -g -Iinc
BUILD_DIR = build
TARGET = day_4.elf
SRCS = main.c src/day_4.c
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.c inc/day_4.h | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: clean all run

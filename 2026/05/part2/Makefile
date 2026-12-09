CC = gcc
CFLAGS = -Wall -Wextra -g -Iinc
TARGET = day_5.elf
SRC = main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: clean all run

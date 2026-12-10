CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = day_six.elf

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(TARGET)

.PHONY: run clean

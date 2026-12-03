TARGET = day_two.elf
SRC = main.c
CC = gcc
CFLAGS = -Wall -Wextra -g

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $^ $(CFLAGS) -o $@

run: $(TARGET)
	./$^

clean:
	rm -f $(TARGET)

.PHONY: all run clean

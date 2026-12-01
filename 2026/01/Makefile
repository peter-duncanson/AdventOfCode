SRC = main.c
CC = gcc
CFLAGS = -Wall -Wextra -g

all: day_one.elf

day_one.elf: $(SRC)
	$(CC) $^ $(CFLAGS) -o $@

run: day_one.elf
	./$^

clean:
	rm -f day_one.elf

.PHONY: all run clean

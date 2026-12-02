SRC = main.c
CC = gcc
CFLAGS = -Wall -Wextra -g

all: day_two.elf

day_two.elf: $(SRC)
	$(CC) $^ $(CFLAGS) -o $@

run: day_two.elf
	./$^

clean:
	rm -f day_two.elf

.PHONY: all run clean

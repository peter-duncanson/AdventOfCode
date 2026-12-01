SRC = main.c
CC = gcc
CFLAGS = -Wall -g 

all: day_one

day_one: $(SRC)
	$(CC) $^ $(CFLAGS) -o $@

run: day_one
	./$^

clean:
	rm -f day_one

.PHONY: all run clean

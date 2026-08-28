CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGETS = pgid_demo

all: $(TARGETS)

pgid_demo: pgid_demo.c
	$(CC) $(CFLAGS) -o pgid_demo pgid_demo.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean

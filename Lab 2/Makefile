CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGETS = race_demo race_fixed

all: $(TARGETS)

race_demo: race_demo.c
	$(CC) $(CFLAGS) -o race_demo race_demo.c

race_fixed: race_fixed.c
	$(CC) $(CFLAGS) -o race_fixed race_fixed.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean

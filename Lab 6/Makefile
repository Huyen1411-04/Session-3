CC = gcc
CFLAGS = -Wall -Wextra -O0 -fno-omit-frame-pointer

all: stack_frame stack_frame.s stack_frame_intel.s

stack_frame: stack_frame.c
	$(CC) $(CFLAGS) -o stack_frame stack_frame.c

stack_frame.s: stack_frame.c
	$(CC) $(CFLAGS) -S stack_frame.c -o stack_frame.s

stack_frame_intel.s: stack_frame.c
	$(CC) $(CFLAGS) -S -masm=intel stack_frame.c -o stack_frame_intel.s

clean:
	rm -f stack_frame stack_frame.s stack_frame_intel.s

.PHONY: all clean

CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGETS = fork_exec_wait zombie_demo orphan_demo daemon_demo

all: $(TARGETS)

fork_exec_wait: fork_exec_wait.c
	$(CC) $(CFLAGS) -o fork_exec_wait fork_exec_wait.c

zombie_demo: zombie_demo.c
	$(CC) $(CFLAGS) -o zombie_demo zombie_demo.c

orphan_demo: orphan_demo.c
	$(CC) $(CFLAGS) -o orphan_demo orphan_demo.c

daemon_demo: daemon_demo.c
	$(CC) $(CFLAGS) -o daemon_demo daemon_demo.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean

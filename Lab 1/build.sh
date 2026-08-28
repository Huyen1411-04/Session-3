#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"




cd "/home/huyen/Downloads/Session 3/Session3c/Lab 1"


echo "=== Đang biên dịch Lab 1 ==="
gcc -Wall -Wextra -O2 -o fork_exec_wait fork_exec_wait.c
gcc -Wall -Wextra -O2 -o zombie_demo zombie_demo.c
gcc -Wall -Wextra -O2 -o orphan_demo orphan_demo.c
gcc -Wall -Wextra -O2 -o daemon_demo daemon_demo.c

echo ">>> Biên dịch thành công: ./fork_exec_wait, ./zombie_demo, ./orphan_demo, ./daemon_demo"

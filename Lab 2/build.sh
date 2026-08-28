#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"




cd "/home/huyen/Downloads/Session 3/Session3c/Lab 2"


echo "=== Đang biên dịch Lab 2 (Race Condition Demo & Fix) ==="
gcc -Wall -Wextra -O2 -o race_demo race_demo.c
gcc -Wall -Wextra -O2 -o race_fixed race_fixed.c

echo ">>> Biên dịch thành công: ./race_demo, ./race_fixed"

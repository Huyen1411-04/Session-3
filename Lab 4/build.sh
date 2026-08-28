#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

echo "=== Đang biên dịch Lab 4 (Memory Layout Demo) ==="
gcc -Wall -Wextra -O2 -o memory_layout memory_layout.c

echo ">>> Biên dịch thành công: ./memory_layout"




#   cd "/home/huyen/Downloads/Session 3/Session3c/Lab 4"
#   ./memory_layout
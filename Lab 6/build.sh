#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

echo "=== Đang biên dịch Lab 5 (C to Assembly & Binary) ==="
gcc -Wall -Wextra -O0 -fno-omit-frame-pointer -S -masm=intel stack_frame.c -o stack_frame_intel.s
gcc -Wall -Wextra -O0 -fno-omit-frame-pointer -S stack_frame.c -o stack_frame.s
gcc -Wall -Wextra -O0 -fno-omit-frame-pointer -o stack_frame stack_frame.c

echo ">>> Tạo thành công: ./stack_frame, stack_frame.s, stack_frame_intel.s"

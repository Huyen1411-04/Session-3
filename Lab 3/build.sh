#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"


# Huong dan:
# Terminal 1: cd "/home/huyen/Downloads/Session 3/Session3c/Lab 3"
# Terminal 1: ./pgid_demo
# Terminal 2: ps -o pid,ppid,pgid,sid,stat,cmd -C pgid_demo





gcc -Wall -Wextra -O2 -o pgid_demo pgid_demo.c


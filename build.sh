#!/bin/bash
set -euo pipefail
CFLAGS="-std=c23 -Wall -Wextra -Wpedantic"

set -x
clang -o main main.c $CFLAGS && ./main

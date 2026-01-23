#!/usr/bin/env bash
set -e
gcc -std=c11 -O2 -Wall -Wextra src/Conv.c src/tF.c src/decToBin.c -o hw1 -lm
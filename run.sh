#!/bin/sh
set -e
gcc -O2 -o main main.c -lm
nice -n 10 ./main > results.txt 2> log.txt
cat results.txt
python3 verify.py

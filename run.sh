#!/bin/bash

if [ "$1" = "--release" ] || [ "$1" = "-r" ]; then
    gcc -DNDEBUG main.c && doxygen && clear && ./a.out
else
    gcc main.c -g && doxygen && clear && ./a.out
fi

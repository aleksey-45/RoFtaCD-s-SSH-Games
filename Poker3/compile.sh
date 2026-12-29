#!/bin/bash
g++ poker3.cpp -o play -O2 -std=c++17 #-fsanitize=undefined
for((i = 1 ;i <= 20; i++)) do
    if test -d "room$i" ; then
        rm -r "room$i"
    fi
done 
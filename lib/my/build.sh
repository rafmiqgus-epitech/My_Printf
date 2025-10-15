#!/usr/bin/env sh
##
## EPITECH PROJECT, 2025
## 
## File description:
## build.sh
##

clang -I../../include -c *.c 
ar rc libmy.a *.o
rm *.o

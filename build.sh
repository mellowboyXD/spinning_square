#!/usr/bin/bash

CC=gcc
CFLAGS=-"Wall -Wextra -g"
LDFLAGS="-lm"

$CC $CFLAGS spin.c -o spin $LDFLAGS

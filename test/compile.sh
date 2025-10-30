#!/bin/bash
make -C .. all
clang -g -o hashmap hashmap.c -lcrypto

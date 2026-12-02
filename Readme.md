# OS_T1_V01_Tursunaliyev — 1-topshiriq, 1-variant

## A qism (Hello World, 4 bosqich)
gcc -E hello.c -o hello.i
gcc -S hello.i -o hello.s
gcc -c hello.s -o hello.o
gcc hello.o -o hello
./hello

## B qism (1-variant)
gcc -Wall -Wextra -o main main.c
./main

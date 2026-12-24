#include <stdio.h>
__attribute__((destructor)) static void last() { printf("destructor 65535\n"); }
__attribute__((destructor(101))) static void first() { printf("destructor 101\n"); }
int main() { printf("main\n"); return 0; }

#include <stdio.h>
struct P { P(const char *s) { printf("%s\n", s); } };
__attribute__((constructor(200))) static void c200() { printf("constructor 200\n"); }
__attribute__((constructor(150 + 1))) static void c151() { printf("constructor 150+1\n"); }
P p300 __attribute__((init_priority(300))) ("init_priority 300");
P p250 __attribute__((init_priority(200 + 50))) ("init_priority 200+50");
int main() { printf("main\n"); return 0; }

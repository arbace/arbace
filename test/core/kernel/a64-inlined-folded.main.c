/* a64-inlined-folded.c's harness: each function's calls of `checked` and what it gives. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int seen; static long sum;
void checked(int n) { seen++; sum += n; }
int ask(int n) { sum = sum * 3 + n; sum %= 1000003; return n * 2 + 1; }
int one(void), two(int), three(int), mixed(int); long far(int);
static void say(const char *name, int r) { printf("%s %d %d %ld\n", name, r, seen, sum); seen = 0; sum = 0; }
int main(void) { for (int v = 1; v < 4; v++) { say("one", one()); say("two", two(v)); say("three", three(v)); say("mixed", mixed(v)); say("far", (int)far(v)); } return 0; }

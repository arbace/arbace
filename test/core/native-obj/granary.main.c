/* Our own writing: each array's bytes, over a stack written full before. */
#include <stdio.h>
#include <string.h>
void row(int); void barn(int, int); long seasons(int); int again(int); int empty(int);
void weigh(const void *p, unsigned long n) { const unsigned char *b = p; for (unsigned long i = 0; i < n; i++) printf("%02x", b[i]); putchar('\n'); }
void fill(void *p, unsigned long n) { memset(p, 0x3d, n); }
void __attribute__((noinline)) scribble(void) { volatile char a[1800]; memset((char *)a, 0xd2, sizeof a); __asm__ volatile("" : : "r"(a) : "memory"); }
int main(void) {
  scribble(); row(1); scribble(); row(7); scribble(); barn(2, 3); scribble(); printf("%ld\n", seasons(6));
  scribble(); printf("%d\n", again(5)); scribble(); printf("%d\n", empty(4)); return 0; }

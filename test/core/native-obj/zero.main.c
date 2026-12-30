/* Our own writing: each object's bytes, over a stack written full before. */
#include <stdio.h>
#include <string.h>
long scalars(int); void room(void); void padded(char, long);
void look(const void *p, unsigned long n) { const unsigned char *b = p; for (unsigned long i = 0; i < n; i++) printf("%02x", b[i]); putchar('\n'); }
void __attribute__((noinline)) scribble(void) { volatile char a[1800]; memset((char *)a, 0xa5, sizeof a); __asm__ volatile("" : : "r"(a) : "memory"); }
int main(void) { scribble(); printf("%ld\n", scalars(40)); scribble(); room(); scribble(); padded(1, -2); return 0; }

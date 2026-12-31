/* Our own writing: the caller of hosted-thread.c, from the first thread and from others. */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
struct odd { char a; short b; char c[5]; };
extern _Thread_local int i1, zero; extern _Thread_local const int fixed; extern _Thread_local char c1, line[70]; extern _Thread_local double d1; extern _Thread_local long many[100]; extern _Thread_local struct odd o1;
extern int plain[3]; extern long double tenth, less, most, minus, half; extern __int128 wide, wider; extern double cut;
_Thread_local int theirs = 9; _Thread_local long their[4] = { 1, 2 }; _Thread_local short near_one;
int *where(int); long step(long); long sum(void); double floats(void); long rest(void); int aligned(void); int apart(void *);
static void say(const char *who) {
  printf("%s %d %d %d %c %s %a %ld %d %s | %d %ld %d | %ld %a %ld | aligned %d\n", who, i1, zero, fixed, c1, line, d1, many[3], o1.b, o1.c, theirs, their[3], near_one, sum(), floats(), rest(), aligned());
}
static void *thread(void *a) {
  say("new"); printf("apart %d\n", apart(a)); int n = *(int *) a;
  for (long i = 0; i < 5; i++) printf("%ld\n", step(i * 7 + (n & 3)));
  *where(1) = 5; *where(2) += 100; *where(50) = 6; strcpy(line, "theirs"); say("done"); return 0;
}
int main(void) {
  pthread_t t; int *mine = where(0);
  printf("%La %La %La %La %La %ld %ld %ld %a\n", tenth, less, most, minus, half, (long) wide, (long) (wide >> 64), (long) (wider >> 64), cut);
  say("first"); for (long i = 0; i < 4; i++) printf("%ld\n", step(i)); say("then");
  for (int i = 0; i < 2; i++) { pthread_create(&t, 0, thread, mine); pthread_join(t, 0); }
  say("still"); printf("%d %d %d\n", plain[0], plain[1], plain[2]); return 0;
}

/* Our own writing: the caller of a64/hosted-atomic.c. */
#include <stdatomic.h>
#include <stdio.h>
int r1(_Atomic int *); long r2(_Atomic long *, long); int mm(signed char *, int); unsigned um(unsigned short *, unsigned); int weak(_Atomic short *), fail(_Atomic signed char *); float ff(_Atomic float *); _Bool bb(_Atomic _Bool *); char *pp(char *_Atomic *); int tail(int *), live(int, int, int, int, int, int, _Atomic int *);
int main(void) { _Atomic int i = -5; _Atomic long l = 0x700000000001; signed char c = -100; unsigned short s = 40000; _Atomic short h = -3, h2 = 5; _Atomic signed char k = -100; _Atomic float f = 0.25f; _Atomic _Bool b = 0; char t[9]; char *_Atomic q = t; int o = 1;
printf("%d %ld", r1(&i), r2(&l, 0x55)); printf(" %lx\n", (long) l); printf("%d", mm(&c, 90)); printf(" %d %u", c, um(&s, 65000)); printf(" %u\n", s); printf("%d", weak(&h)); printf(" %d", h); printf(" %d", weak(&h2)); printf(" %d\n", h2); printf("%d", fail(&k)); printf(" %d %g", k, ff(&f)); printf(" %g %d %d\n", f, bb(&b), b); printf("%d", (int) (pp(&q) - t)); printf(" %d %d", (int) (q - t), tail(&o)); printf(" %d %d", o, live(1, 2, 3, 4, 5, 6, &i)); printf(" %d\n", i); return 0; }
void __atomic_feraiseexcept(int x) { } /* (libatomic's, which gcc's code calls) */

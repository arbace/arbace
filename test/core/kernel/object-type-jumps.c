/* A ferry whose hold is measured in a type's name: what stands in the size of a cast's, a compound literal's or a va_arg's variably modified type may leave
   the function, the loop or the block, read a volatile object or write an array's element, and C does it there, an element's size before its array's and both before
   the operand (doc/core/SPEC.md §15.72). Judged against gcc's object of this file, linked with object-type-jumps.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: type-jumps */
/* (a volatile read whose value nothing asks for shows in no number: `tide` is named once in each of two functions, however an object reaches it) */
/* c2r-relocs: tide */
typedef __builtin_va_list list;
extern int log_book, deck[4];
extern volatile int tide;
int note(int n);
long loft(int n, void *p) { return (long)(char (*)[({ if (n != 3) return 0; 4; })])p; }
int sail(int n, void *p) { int trips = 0; for (int i = 0; i < 5; i++) { p = (char (*)[({ if (i == n) break; 4; })])p; trips += 10; } return trips + (p == 0); }
int skip(int n, void *p) { int trips = 0; for (int i = 0; i < 5; i++) { p = (char (*)[({ if (i == n) continue; 4; })])p; trips += 10; } return trips + (p == 0); }
int moor(int n, void *p) { int trips = 1; p = (char (*)[({ if (n > 2) goto quay; 4; })])p; trips += 10; quay: return trips * 2 + (p == 0); }
int berth(int n, void *p) { switch (n) { case 1: p = (char (*)[({ if (*(char *)p) break; 4; })])p; return 5; default: return 6; } return 8; }
int crate(int n, void *p) { void *q = (char (*)[({ if (n < 0) return -1; 4; })]){ p }; return q == p; }
int crates(int n, void *p) { void *q = (char (*[2])[({ if (n < 0) return -1; 4; })]){ p, 0 }[n & 1]; return q == p; }
int hail(int n, ...)
{
	list l;
	void *a = 0;
	int last = 9;
	__builtin_va_start(l, n);
	a = __builtin_va_arg(l, typeof(char (*)[({ if (n == 0) goto ashore; 4; })]));
	last = __builtin_va_arg(l, int);
ashore:
	__builtin_va_end(l);
	return last + (a == 0) * 100;
}
int hailed(int n, void *p) { return hail(n, p, 42); }
/* (the order alone, no witness of what type-jumps loses: its size's calls were always seen) */
int order(int n, void *p) { log_book = 0; p = (char (*)[note(1)][({ if (n == 7) return log_book; note(2); })])(note(3), p); return log_book * 10 + (p == 0); }
int horn(int n, void *p) { log_book = 0; p = (void *)(char (*(*)(void))[note(n)][note(n + 1)])p; return log_book * 10 + (p == 0); }
int stow(int n, void *p) { p = (char (*)[({ deck[1] = n; 4; })])p; p = (char (*)[deck[2] += n])p; return deck[1] * 100 + deck[2]; }
int count(int n, ...) { list l; __builtin_va_start(l, n); void *p = (char (*)[__builtin_va_arg(l, int)])&n; int next = __builtin_va_arg(l, int); __builtin_va_end(l); return next + (p == 0); }
int counted(void) { return count(1, 20, 30); }
int sounding(void *p) { p = (char (*)[tide])p; return p == 0; }
int soundings(int n, void *p) { p = (char (*)[tide + n])p; return p == 0; }
int empty_hold(int n) { int r = (char (*)[({ if (n != 3) return 7; 4; })])0 == 0; return r + 10; }
int watch(int n, void *p) { int r = 0; for (; r < 9 && (char (*)[({ if (r > n) return r * 100; 4; })])p; ) r++; return r; }
int both(int n, void *p) { return n && (char (*)[({ if (n > 3) return 40; 4; })])p; }
/* (what C does not evaluate: a query's type, a prototype's) */
int idle(int n, void *p) { p = (void *)(void (*)(char (*)[({ if (n != 3) return 0; 4; })]))p; return (int)sizeof((char (*)[({ if (n != 3) return 0; 4; })])p) + (p == 0); }

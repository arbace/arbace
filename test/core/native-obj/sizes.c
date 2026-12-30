/* Our own writing (knative-1226): the bytes behind a pointer, asked in an inline function, known where it is called.
 * nobj-regs: body
 * nobj-mutant: sizes-none
 * nobj-mutant: sizes-one
 */
typedef unsigned long ul;
extern int spilled; extern char *whence(void);
static inline __attribute__((always_inline, gnu_inline)) ul put(char *to, char with, ul n)
{
	ul most = __builtin_object_size(to, 1), all = __builtin_object_size(to, 0);
	if (n > most) { spilled += 1; n = most; }
	for (ul i = 0; i < n; i++) to[i] = with;
	return all == (ul)-1 ? 0 : all;
}
struct badge { char owner[12]; int id; char tail[]; };
char big[40]; struct badge badge = { .id = 77 };
ul plain(ul n) { return put(big, 'p', n); }
ul later(ul n) { return put(big + 30, 'q', n); }
ul member(ul n) { return put(badge.owner, 'm', n); }
ul unknown(ul n) { return put(whence(), 'u', n); }
/* (named as a head of our reader's forms is) */
static inline __attribute__((always_inline)) ul lit(char *a, ul n) { return put(a, 'x', n) + put(a + 4, 'y', n); }
ul local(ul n) { char room[9] = { 0 }; ul r = lit(room, n) * 100; for (int i = 0; i < 9; i++) r += room[i]; return r; }
ul least(char *p) { return __builtin_object_size(p, 2) + __builtin_object_size(big + 8, 3); }

/* Our own writing (khost-1226): a condition that asks a static function which gives an integer: the arm that never runs names nothing.
 * nobj-no-undef: nowhere
 * nobj-mutant: asm-asks
 * nobj-mutant: dead-built
 * nobj-mutant: dead-unasked
 * nobj-mutant: asm-given
 */
typedef unsigned long ul;
extern int nowhere[];
static inline ul mask(void) { return 0; }
static inline int wide(int bits) { int r = bits; if (bits > 32) r = bits - 32; return r; }
/* another definition may take this one's place */
__attribute__((weak)) int may(void) { return 0; }
int start(int x) { if (mask()) return nowhere[x]; if (wide(40) != 8) x += nowhere[1]; else x += 5; return x + 1; }
int asked(int x) { if (may()) return x * 100; return x; }
/* one part of a conjunction is 0, the others are asked all the same; and two literals compared */
static int count; static int counted(void) { return ++count; }
/* what stands behind the part that is 0 is not evaluated */
int behind(int x) { if (counted() && x > 1 && mask() && nowhere[6]) return -1; return x + count; }
int part(int x) { if (counted() && 0) x = nowhere[2]; if (x > 2 && mask() && counted()) x = nowhere[3]; return x * 10 + count; }
/* a way in metres, its unit given as a text: one that nobody knows stands first and names what isn't there */
#define METRES(way, unit) ({ int m = 0; if (__builtin_strcmp(unit, "km") && __builtin_strcmp(unit, "mi")) m = nowhere[4]; else if (!__builtin_strcmp("mi", unit)) m = (way) * 1609; else m = (way) * 1000; m; })
int compared(int a, int b) { return METRES(a, "km") * 2 - METRES(b, "mi"); }
/* an argument that isn't known, and isn't asked: this one is left out, that one is still evaluated */
struct parcel { int marks; struct parcel *behind; };
static inline _Bool ticks(const struct parcel *p) { return 0; }
static inline _Bool wet(const int *marks) { return 0; } static inline _Bool leaks(const struct parcel *p) { return wet(&p->marks); }
int unwrap(struct parcel *p) { if (ticks((p->marks += 3, p))) return -p->marks; if (leaks(p->behind)) p->marks = nowhere[7]; if (ticks(p->behind)) return nowhere[5]; return p->marks; }
static void sealed(int *from, int *to, int k) { if (0 && k) count++; }
void seal(int *n) { sealed(nowhere, nowhere + 6, 1); sealed(n, n, (*n)++); }
/* the same of a function another unit may call, but not of a weak one */
void closed(int *from, int *to) { }
__attribute__((weak)) void opened(int *n) { }
void shut(int *n) { closed(nowhere + 12, nowhere + 13); opened(n); }
int left(int x) { if (wide(x) == 3) return 1; if (!mask()) x++; return x; }
/* code no run gets to, and a function that it alone calls */
static int loaded(void) { return nowhere[8] != 1 ? 0 : counted(); }
int either(int a) { if (1) { if (a > 5) return 0; return a; } return loaded(); }
/* a loop whose step only jumps, to a label no run gets to otherwise; the first body gives back, so not even the step runs */
int knocks(int a) { for (int door = a; ; ({ goto nobody; })) { count++; if (a >= 0) return door + 1; else return door * 2; if (0) nobody: return -1; } }
int walks(int a) { int way = 0; for (;; ({ if (way > 40) goto home; way += 3; })) { way += a; count++; if (0) { home: way -= 40; break; } } return way * 100 + count; }
int after(int a) { goto end; a = loaded(); again: return a * 3; end: if (a > 2) goto again; return a; a += loaded(); }
/* the same of a `while`, whose dead arm stands first, and of one that holds another */
int spilt(int a) { while (a) { if (0) { full: a = a / 2; return a + 50; } if (a > 9) goto full; if (a & 1) return a * 3; a--; } return 0; }
int nested(int a) { int n = 0; do { for (; n < 90; ({ goto next; })) { n += a; if (n % 2) return n; } if (mask()) { next: n++; } } while (n < 20); return -n; }
/* what a static function decides ends the way too; and a local written only where nothing gets to holds its first value */
static inline _Bool mapped(const int *m) { return 0; }
int ends(int *m, int n) { if (!mapped(m)) { if (n) *m += n; return *m; } for (int i = 0; i < n; i++) m[i] = nowhere[i]; return nowhere[9]; }
int once(int *m, int a) { _Bool again = 0, apart = 0; if (mapped(m)) { again = a > 2; apart = 1; } if (again) return nowhere[10]; if ((apart || mapped(m)) && a) return nowhere[11]; return a + 1; }
/* a switch on what a static function gives */
static inline int stage(const int *m) { return 2; }
int staged(int *m) { int r = 0; switch (stage(m)) { case 1: r = nowhere[14]; break; case 2: r = *m; case 3: r++; break; case 4: r = nowhere[15]; } return r; }
/* a part that decides a disjunction, behind one that isn't known; one that is 0 whatever the other is; a statement expression with an effect and a known value */
#define TOLD(c) ({ _Bool so = (c); count += so * 2 - 1; so; })
static inline _Bool insured(const struct parcel *p) { return p->behind && (p->marks & 0); }
static struct parcel *lost(struct parcel *p) { if (TOLD(3 > 2)) return 0; return p + nowhere[16]; }
int posted(struct parcel *p) { if (p->marks >= 90 || !insured(p)) return p->marks - 1; return nowhere[17]; }
int weighed(struct parcel *p) { if (insured(p)) return nowhere[19]; if (lost(p) || counted() > 1000 || !insured(p)) count += 2; else count = nowhere[18]; return count; }
/* an argument whose name is no symbol to a reader */
enum { nil = 1 }; static void quietly(int *from, int *to, _Bool loud) { if (0 && loud) count++; }
int hushed(int n) { quietly(nowhere, nowhere + 1, nil); return n + nil; }
/* a function that gives an integer whatever it is given: a member, or what is still evaluated */
struct cart { int *wheel; union { struct parcel load; long x; }; };
static inline int heavy(struct parcel p) { return 0; }
static inline _Bool off(void) { return 0; }
static inline _Bool over(int *from) { return !off() || *(volatile int *)from; }
int carted(struct parcel *p) { struct cart c = { 0 }; c.load = *p; if (heavy(c.load)) { if (c.load.marks & 1) return nowhere[21]; return nowhere[20]; } return c.load.marks; }
int given(int *p) { if (!over(p + counted())) return nowhere[22]; return count; }

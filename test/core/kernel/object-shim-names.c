/* What the C shim of a function left to it must declare though no operation names it (C2R_LEAVE=1, doc/core/SPEC.md §15.38): gcc reads the text whole.
   Functions and an object in a branch a constant leaves out; the function a declaration's typeof names; a type defined in the declaration of an object that is the
   Rust's, by its tag and by an enumerator. Judged against gcc's object of this file (object-shim-names.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-mutant: shim-dead-names */
/* c2r-mutant: shim-dead-decl */
/* c2r-mutant: shim-typeof-def */
/* c2r-mutant: shim-tag-lost */
#define FAR (__builtin_frame_address(1) == (void *)1)	/* what c2r has no form of; 0 always */
#define SMALL_MACHINE (sizeof(long) == 4)
static int count;
static int margin = 5;	/* named by a branch left out alone, as split and carry are */
static inline int split(long v) { return (int)(v >> 16) + (int)v; }
static __attribute__((__noinline__)) void carry(int v) { count -= v; }
static __attribute__((__noinline__)) int fold(long v) { count++; return (int)(v % 97); }
int digest(long v) {
  int r = 1;
  if (SMALL_MACHINE) { carry(margin); r = 2; }
  return r * (SMALL_MACHINE ? split(v) : fold(v)) + FAR;
}
/* named by what is declared in such a branch: a cleanup's handler, an alignment, a typeof's call, an array's size */
static void sweep(int *p) { count += *p; }
static __attribute__((__noinline__)) void tidy(int *p) { count += *p * 2; }
static __attribute__((__noinline__)) short measure(int v) { return (short)(v + count); }
static long pages[6];
static long lines[2];
int swept(int n) {
  int r = 0;
  if (n) { int kept __attribute__((__cleanup__(sweep))) = n; r += kept; }
  if (SMALL_MACHINE) {
    int gone __attribute__((__cleanup__(tidy))) = n;
    __typeof__(measure(n)) part = 3;
    char room[sizeof pages];
    int apart __attribute__((__aligned__(sizeof lines))) = 1;
    r += gone + part + (int)sizeof room + apart;
  }
  return r + FAR;
}
int others(int i) { int v = i; tidy(&v); pages[i] += v; lines[i & 1]++; return measure(i) + (int)pages[i] + (int)lines[i & 1]; }

/* a local and a member of a function's name name no function */
struct box { int carry; };
int plain(struct box *b, int split) { return b->carry + split + FAR; }

/* a second name declared by typeof of a function that is the Rust's */
static __attribute__((__noinline__)) int raise_count(int by) { return count += by; }
extern __typeof__(raise_count) add_more __attribute__((__weak__, __alias__("raise_count")));
int added(int n) { return add_more(n) * 10 + FAR; }

/* types defined where an object is */
static struct room { char c; void *own; long used[3]; } rooms[2] = { { 1 }, { 2 } };
static enum { COLD = 3, WARM = 7 } state = COLD;
static int (*const turn)(int) = added;
int room_of(int i) { rooms[i].used[1] += i; return rooms[i].c + (int)rooms[i].used[1] + state; }
int laid(int i) { return (int)__builtin_offsetof(struct room, used) + (int)sizeof(struct room) + i * WARM + FAR; }
int warmer(void) { state = WARM; return turn(1); }

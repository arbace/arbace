/* The fixture of bin/core-kernel c2r-abi-probe --judge (doc/core/SPEC.md §15.47): types alone, of the shapes a kernel's have, and no word of how
   they are to be asked: that the probe makes from them. Each control is one planted fault of c2r's that must show in its own part: 1 layout, 2 by
   value, 3 padding, 4 enums and narrow types. Arbace's own, EPL-1.0. */
/* c2r-flags: -std=gnu11 -funsigned-char -ffreestanding -fms-extensions -fshort-wchar -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-common -fstrict-flex-arrays=3 -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all -mno-sse -mno-mmx -mno-sse2 -mno-80387 -mno-fp-ret-in-387 */
/* abi-refused: 12 functions, those that take or give low: gcc and rustc place them differently (§15.60), 9; and three of tail, whose array begins inside its size (§15.45) */
/* abi-mutant: bit-pos 1 */
/* abi-mutant: by-value 2 */
/* abi-mutant: copy-pad 3 */
/* abi-mutant: value-pad 3 */
/* abi-mutant: pad-union 3 */
/* abi-mutant: enum-consts 4 */
enum state { OFF, ON, GONE = -1 };
enum small { NONE, SOME = 200 } __attribute__((packed));
enum far { NEAR = 1, FAR = 1ul << 40 };
struct nothing { };
struct pair { unsigned char kind; int n; };
struct key { char c; int i; char d; };
struct lock { struct nothing dep; unsigned short head, tail; void *owner; };
struct tail { long n; int used; unsigned short item[]; };
struct flags { unsigned a : 3, b : 11, : 2; signed c : 5; _Bool on : 1; unsigned long wide : 37; unsigned char last; };
struct low { unsigned char tag; struct { unsigned low : 5, high : 7; } in; } __attribute__((packed));
struct three { struct { unsigned char t; unsigned short v; } __attribute__((packed)) e[3]; };
struct line { long a; char b; } __attribute__((aligned(64)));
struct timer { int kind; union { struct { void *at; int n; void *next; } wait; struct { int clock; long until; } sleep; unsigned char raw[24]; }; _Bool armed; enum small size; enum state state; };
typedef struct { unsigned long bits[2]; } set_t;
typedef struct { int count; } count_t;
struct whole { struct key k[2]; struct flags f; set_t set; count_t users; int (*call)(struct pair, enum state, _Bool); enum far far; struct tail *tail; struct lock lock; };
union word { long l; struct { short lo; char mid; } p; unsigned char b[8]; };
struct low low_of(struct low s, union word w);
struct three three_of(struct three s, struct timer t);
struct whole whole;
struct line lines[2];
union spot { unsigned short at, by; } __attribute__((packed));
struct slot { unsigned char op; union spot s; } slots[2];
/* objects that look like functions or tags: the probe cuts them away, or both of its halves would define them */
unsigned long seen_ids[(((70) + ((sizeof(long) * 8)) - 1) / (sizeof(long) * 8))];
_Bool seen_any;
void (*seen_late)(void);
_Static_assert(sizeof seen_ids == 16, "of an object that is cut away");
int use(struct whole *w, enum state s, enum small z, set_t set, count_t c, struct tail *t) { return w->k[0].i + s + z + set.bits[0] + c.count + t->used + low_of((struct low){ 1 }, (union word){ 2 }).tag + three_of((struct three){ 0 }, (struct timer){ 0 }).e[0].t + (int)lines[1].a; }

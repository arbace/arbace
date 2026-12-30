/* Our own writing (knative-1226): objects, their sections and symbols, addresses in them, strings, block statics.
 * nobj-mutant: data-skew
 * nobj-mutant-arm64: weak-near
 * nobj-mutant: byte:digits:3
 * nobj-mutant: local-section
 * nobj-section: .init.text AX
 * nobj-section: .data..once_only WA
 * nobj-section: .data..block WA
 * nobj-section: .init.rodata A
 * nobj-section: .marks A
 * nobj-no-undef: the_stack
 */
#ifdef __aarch64__
register unsigned long the_stack asm("sp");
#else
register unsigned long the_stack asm("rsp"); /* no object: gcc's holds no symbol of it */
#endif
extern int far_one;
extern int far_fn(int);
extern int maybe(int) __attribute__((weak));
const unsigned char digits[5] = { 1, 2, 3, 250 };
int counter __attribute__((section(".data..once_only"))) = 5;
static int hidden_one, seen = 3;
const short halves[] __attribute__((section(".init.rodata"))) = { -1, 2, -3 };
int *ptrs[4] = { &counter, &far_one, 0, &seen };
static const char *const names[] = { "one", "two and a half and more than thirty-one bytes", "", "one" };
const char nul_inside[] = "a\0b", *const tail = "xyz" + 1;
struct op { const char *name; int (*fn)(int); struct op *next; unsigned char tag:3, more:5; long big; };
static int neg(int x) { return -x; }
static struct op second = { "neg", neg, 0, 5, 17, -1 };
struct op first = { .name = "far", .fn = far_fn, .next = &second, .big = 0x123456789abcdefL };
const char *last_byte = (const char *)&second + sizeof second - 1;
unsigned long as_number = (unsigned long)&halves[2];
long zeroed[9] = { 0 };
__attribute__((weak)) int weakling(int x) { return x + hidden_one; }
int other_name(int) __attribute__((alias("weakling")));
int __attribute__((section(".init.text"))) start_it(void) { hidden_one = 40; return far_fn(3) + weakling(2); }
int next_id(void) { static int id = 100; static int *at = &id; return (*at)++; }
int has_maybe(void) { return maybe != 0; }
const char *name_of(int i) { return names[i]; }
int walk(int x) { struct op *o; for (o = &first; o; o = o->next) x = o->fn(x) + o->tag - o->more + (int)(o->big >> 40) + o->name[0]; return x; }
int sum_all(void) { int i, n = 0; for (i = 0; i < 4; i++) if (ptrs[i]) n += *ptrs[i]; for (i = 0; i < 3; i++) n = n * 3 + halves[i]; for (i = 0; i < 5; i++) n += digits[i]; return n + (int)zeroed[8]; }
int in_block(void) { static int n __attribute__((section(".data..block"))); return n += 3; } /* (krev-1226) a name that is no C identifier, on a block's static */
static int kept __attribute__((used, section(".discard.kept"))) = 7;
asm(".section \".marks\",\"a\"\n.balign 8\n.quad start_it, other_name + 4\n.previous");

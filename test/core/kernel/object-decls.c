/* K3-S7 (doc/core/SPEC.md §15.19): declarations an object build's unit holds, each a shape c2r refused or changed before: an
   array named before its definition completes it, an enumerator the reader takes for no symbol, a constant address through an
   integer, attributes after a pointer's `*`, a file-scope asm naming an internal object, a member of no size where a bit-field's
   run begins, gcc's isdigit folded, a structure only a member's function pointer names. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-decls.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: #[used] */
/* c2r-text: link_section = ".data.keep" */
/* c2r-no-undef: isdigit */
/* c2r-mutant: array-late */
/* c2r-mutant: static-iptr */
/* c2r-mutant: ptr-attrs */
/* c2r-mutant: fasm-sym */
/* c2r-mutant: bit-empty-member */
/* c2r-mutant: isdigit-call */
/* c2r-mutant: fnp-struct */
enum { false, true };

struct row { const char *name; int n; };
extern const struct row rows[];
extern const char digits[];

int rows_sum(int k) {
  int s = 0, i;
  for (i = 0; i < k; i++) s += rows[i].n + digits[i];
  return s;
}

const char digits[] = "0123456789";
const struct row rows[] = { { "one", 1 }, { "two", 20 }, { "three", 300 } };

int even(int v) {
  int r = false;
  if (v % 2 == 0) r = true;
  return r;
}

/* the address of an object and of a function, each through an integer, kept in a section of its own */
static void * __attribute__((__used__)) __attribute__((__section__(".data.keep"))) keep_rows = (void *)(unsigned long)&rows;
static void * __attribute__((__used__)) __attribute__((__section__(".data.keep"))) keep_even = (void *)(unsigned long)&even;

/* a table's entry assembled at file scope, naming an internal object */
static int hidden = 41;
asm(".pushsection .data\n"
    ".globl hidden_at\n"
    ".balign 8\n"
    "hidden_at:\n"
    "\t.quad hidden\n"
    ".popsection\n");
int hidden_next(void) { return ++hidden; }

struct nolock {};
struct part { int a; struct nolock lock; unsigned on : 1; unsigned level : 3; int b; };

int part_sum(struct part *p) {
  p->on = 1;
  p->level = 5;
  return p->a + p->b + p->level * 100 + p->on * 1000 + (int)sizeof *p;
}

int count_digits(const char *s) {
  int n = 0;
  while (*s) n += __builtin_isdigit(*s++);
  return n;
}

/* a structure named by an operations table's function pointer alone */
struct handle { int fd; };
struct ops { int (*open)(struct handle *h); int (*id)(int v); };
int call_id(const struct ops *o, int v) { return o->open ? -1 : o->id(v); }

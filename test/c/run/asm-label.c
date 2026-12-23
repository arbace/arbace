/* ci-run verdict: exit 0. An asm label is the symbol of a function or an object (gcc's extension): two C names of one symbol are
   one thing, a library's function is reached by its symbol under another name, a C name that is another's symbol is not that one,
   the alias attribute names symbols, the first declaration with a label gives it to the uses before and after. Before
   c-left-3-1223 the label was ignored: "undefined function". Checks itself. */
#include <stddef.h>

int foo(void) __asm__("bar_sym");
int foo(void) { return 7; }
extern int by_symbol(void) __asm__("bar_sym");
int aliased(void) __attribute__((alias("bar_sym")));

int counter __asm__("cnt_sym") = 5;
extern int cnt_sym;
extern int again __asm__("cnt" "_sym");
extern int alias_object __attribute__((alias("cnt_sym")));

static int hidden __asm__("hid_sym") __attribute__((used)) = 11;
extern int seen __asm__("hid_sym");
static __attribute__((used, noinline)) int impl(int x) { return x * 3; }
extern int api(int) __asm__("impl");

extern double root(double) __asm__("sqrt");
extern size_t my_len(const char *) __asm__("strlen");

/* each one's symbol is the other's C name */
int plain(void) __asm__("other");
int plain(void) { return 1; }
int swapped(void) __asm__("plain");
int swapped(void) { return 2; }
int alias_plain(void) __attribute__((alias("plain")));
static int hid_fn(void) __asm__("hid_fn_sym");
static __attribute__((noinline)) int hid_fn(void) { return 9; }
int alias_hid(void) __attribute__((alias("hid_fn_sym")));
extern int of_plain(void) __asm__("plain"), of_other(void) __asm__("other");

int late(void);
int use_late(void) { return late(); }
int late(void);
int late(void) { return 21; }

/* a program's own function of a library's C name under another symbol: the library's stays the library's */
size_t strnlen(const char *, size_t) __asm__("my_strnlen");
size_t strnlen(const char *s, size_t n) { (void)s; return n + 100; }
extern size_t libs(const char *, size_t) __asm__("strnlen");

/* a block's static object has the label's symbol too, and a declaration of the unit reaches it by that */
extern volatile int block_symbol;
static int read_block(void) { return block_symbol; }
int block_static(void) { static volatile int count __asm__("block_symbol") = 5; return ++count; }
int main(void) {
  extern int in_block(void) __asm__("bar_sym");
  extern int block_object __asm__("cnt_sym");
  int (*fp)(void) = by_symbol;
  volatile double nine = 9;
  if (foo() != 7 || by_symbol() != 7 || in_block() != 7 || aliased() != 7 || fp() != 7) return 1;
  cnt_sym++;
  again += 10;
  block_object += 100;
  if (counter != 116 || alias_object != 116) return 2;
  seen++;
  if (hidden != 12 || api(5) != 15) return 3;
  if (root(nine) != 3 || my_len("four") != 4) return 4;
  if (plain() != 1 || swapped() != 2 || of_plain() != 2 || of_other() != 1 || alias_plain() != 2 || alias_hid() != 9) return 5;
  if (late() != 21 || use_late() != 21) return 6;
  char *volatile s = "abc";
  if (strnlen(s, 2) != 102 || libs(s, 9) != 3) return 7;
  if (block_static() != 6 || block_symbol != 6 || block_static() != 7 || read_block() != 7) return 8;
  return 0;
}

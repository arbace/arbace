/* Objects of thread storage (C23 6.2.4p4: `_Thread_local`, `thread_local`, GNU's `__thread`): one object a thread, each set by its
   initializer when its thread starts. A Rust `static mut` is one object for every thread, and c2r printed each so, in silence
   (ci's one thread could not tell; two threads would read each other's writes). c2r refuses by name every function that names
   one: at file scope, internal or external, a member's address taken, a block's static, an extern declared before its
   definition, a compound literal's (doc/core/SPEC.md §15.27, C2R-T-B1). A function naming none stays printed. ci: 2 12 5 6 6 8 42.
   Control tls-plain (the pins: the refusal removed, each function printed plain). Arbace's own, EPL-1.0.
   c2r-expect: file_static not-yet static: the object of thread storage st: not yet
   c2r-expect: file_extern not-yet static: the object of thread storage gt: not yet
   c2r-expect: member not-yet static: the object of thread storage tp: not yet
   c2r-expect: block not-yet static: the object of thread storage n: not yet
   c2r-expect: declared not-yet static: the object of thread storage et: not yet
   c2r-expect: literal not-yet compound-lit: a compound literal of thread storage: not yet */
#include <stdio.h>
struct pt { int x, y; };
static _Thread_local int st = 1;
_Thread_local int gt = 2;
thread_local struct pt tp = {3, 4};
extern _Thread_local int et;
static int file_static(void) { return ++st; }
static int file_extern(void) { return gt += 10; }
static int *member(void) { return &tp.y; }
static int block(void) { static thread_local int n = 5; return ++n; }
static int declared(void) { return et; }
static int literal(void) { int *p = &(static thread_local int){7}; return ++*p; }
static int plain(int a) { return a * 2; }
_Thread_local int et = 6;
int main(void)
{
  int a = file_static(), b = file_extern(), c = ++*member(), d = block(), e = declared(), f = literal();
  printf("%d %d %d %d %d %d %d\n", a, b, c, d, e, f, plain(21));
  return 0;
}

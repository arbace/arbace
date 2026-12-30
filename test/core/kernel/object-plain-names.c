/* A static by its name, a function pointer asked and called by name (doc/core/SPEC.md §15.48, rules 6 and 7); and where not: a volatile
   static, a pointer against a function address that is not null, a part of an aligned object. A static read by name is unsafe where a
   local is not: its store into a union's member, safe by itself, keeps its block (kept, alone), and the static's address needs none (lent).
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-names.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: static-write */
/* c2r-mutant: fnp-null-any */
/* c2r-mutant: tidy-static */
/* c2r-mutant: union-lent */
/* c2r-text: pub unsafe extern "C" fn alone(v: i32) -> i32 { */
/* c2r-text: pub extern "C" fn lent(v: i32) -> i32 { */
/* c2r-text: .unwrap()( */
/* c2r-text: .is_some() */
/* c2r-text: read_volatile(&raw const ticks) */
/* c2r-no-text: (&raw const count).read() */
/* c2r-no-text: null_call */
typedef int (*step)(int);
struct ops { step up, down; int bias; };
struct pair { int a, b; };
static int count, order;
static volatile int ticks;
static struct pair last;
static _Alignas(64) int wide;
static unsigned char on;
static int inc(int v) { count++; return v + 1; }
static int twice(int v) { count = count * 2 + 1; return v * 2; }
static struct ops ops = { inc, 0, 5 };
step hook;
static int noted(int v) { order = order * 10 + v; return v; }
int state(int v) { struct pair was = last; last = (struct pair){ v, was.a }; wide += v; wide = wide ^ count; on = v & 1; ticks = ticks + 1; return was.a * 1000 + was.b * 100 + wide + on + ticks; }
int run(int v) { int r = 0; if (ops.up) r += ops.up(v); if (!ops.down) ops.down = twice; else r += (*ops.down)(r); return r * 1000 + count + ops.bias++; }
void set_hook(int k) { hook = k == 0 ? (step)0 : k == 1 ? inc : k == 2 ? twice : (step)8; }
int hooked(int v) {
  if (hook == (step)8) return -8;
  if (hook == 0) return -1;
  return (hook == inc) * 10000 + (hook != twice) * 1000 + hook(noted(v)) + order;
}
step pick(int k) { noted(k); return k ? inc : twice; }
typedef union { int i; float f; void *p; } word;
int kept(int v) { word w; w.i = count; return w.i + v; }
int alone(int v) { word w; w.i = order + v; return v; }
int lent(int v) { word w; w.p = &count; return v + 1; }
int turn(int v) { return pick(v & 1)(noted(v)) * 1000 + order % 1000; }

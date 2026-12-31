/* An assertion of an always_inline function that one of its callers leaves open is that caller's alone (doc/core/SPEC.md §15.56): gcc 15.2 makes a copy of `store` in each
   function that calls it, straight or through `store_twice`, and asks there. `mixed` hands it a difference that gcc knows to be 0 and c2r doesn't, so `mixed` is left to C, by its
   name; `between` has a body of its own, so its caller `outside` is not named; the others have the text without the call, as gcc has them. The mutant leaves `store` to C, and all its callers with it.
   `far` is left to C as well: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that `store_twice` hands on twice. Arbace's own, EPL-1.0. */
/* c2r-refused: mixed: an assertion c2r cannot decide: the call of no_room under a condition that asks __builtin_constant_p, where gcc inlines store */
/* c2r-refused: deeper: an assertion c2r cannot decide: the call of no_room under a condition that asks __builtin_constant_p, where gcc inlines store */
/* c2r-refused: between: an assertion c2r cannot decide: the call of no_room under a condition that asks __builtin_constant_p, where gcc inlines store */
/* c2r-refused: far: an assertion c2r cannot decide */
/* c2r-printed: store store_twice near known outside */
/* c2r-gcc-refuses: call to 'no_room' declared with attribute error: no room */
/* c2r-mutant: sites-roots */
/* c2r-mutant-refused: an assertion c2r cannot decide: its condition depends on __builtin_constant_p */
#define ALWAYS static inline __attribute__((__always_inline__))
void no_room(void) __attribute__((__error__("no room")));
int ask(void);
ALWAYS int store(int *to, int at, int room) { if (__builtin_constant_p(room - at) && room - at < 1) no_room(); to[0] = at; return room; }
ALWAYS int store_twice(int *to, int at, int room) { return store(to, at, room) + store(to + 1, at, room); }
int near(int *to) { return store(to, 3, 8); }
int far(int *to, int at) { return store_twice(to, at, 8); }
int known(int *to) { return store_twice(to, 1, 2) + near(to); }
int mixed(int *to) { int n = ask(); return store(to, n, n); }
int deeper(int *to) { int n = ask(); return store_twice(to, n, n); }
static int between(int *to, int n) { return store(to + n % 2, n, n); }
int outside(int *to) { return between(to, ask()) + between(to + 2, ask()); }

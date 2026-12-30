/* A member that is set to a number and then, on some path, by the running program (doc/core/SPEC.md §15.55): gcc may know the number, but the member can hold anything, so a condition over it
   is open though something else is asked for, a literal or another argument, or nothing is. gcc keeps each of these calls (-O1 and -O2). c2r took the known number for all that the member
   holds and dropped them without a word. `own` and `chosen`, where the member itself is asked for, stay decided; `plain` asks nothing and is printed with its call. The others are refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: here: an assertion c2r cannot decide */
/* c2r-refused: calls: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines behind */
/* c2r-refused: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines given */
/* c2r-printed: behind plain given own chosen */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-blurred */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
int ask(int);
struct slot { int kind, fill; };
int here(int k) { struct slot s = { 0 }; if (k) s.fill = ask(k); if (__builtin_constant_p(8) && s.fill > 30) past(); return s.fill; }
ALWAYS int behind(int size, struct slot *s) { if (__builtin_constant_p(size) && s->fill > 30) past(); return s->fill; }
ALWAYS int plain(struct slot *s) { if (s->fill > 30) past(); return s->fill; }
ALWAYS int given(int size, struct slot s) { if (__builtin_constant_p(size) && s.fill > 30) past(); return s.fill; }
int calls(int k) { struct slot s = { 0 }; if (k) s.fill = ask(k); return behind(8, &s) + plain(&s) + given(8, s); }
int own(int k) { struct slot s = { 0 }; if (k) s.fill = ask(k); if (__builtin_constant_p(s.fill) && s.fill > 30) past(); return s.fill; }
int chosen(int k) { struct slot s = { 0 }; if (k) s.fill = ask(k); if (__builtin_constant_p(s.fill) ? s.fill > 30 : 0) past(); return s.fill; }

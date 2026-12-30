/* K3 (doc/core/SPEC.md §15.20): names the unit declares weak and doesn't define, used by their addresses, each in two: the first of a pair another unit defines,
   the second nobody does, whose address is 0. The unit's text is one for both: it is the linker that knows. Judged by core-kernel c2r-objects-judge against
   gcc's object of this file, linked with object-weakref.main.c. The refusals: object-weakref-refused.c. Arbace's own, EPL-1.0. */
/* c2r-text: ".weak lacking" */
/* c2r-statics: at at_none */
/* c2r-opt: 2 */
/* c2r-mutant: weak-ref */
/* c2r-mutant: weak-null */
struct step { int code; int (*act)(int); };
struct sealed;
extern int visit(const struct step *s);               /* the harness's: -1 for none */

/* a table that ends in a 0, given on and gone through */
extern const struct step present[] __attribute__((weak));
extern const struct step lacking[] __attribute__((weak));
int given(void) { return visit(present); }
int given_none(void) { return visit(lacking); }
static int length(const struct step *s) { int n = 0; if (!s) return -1; while (s[n].code) n++; return n; }
int goes(void) { return length(present); }
int goes_none(void) { return length(lacking); }
int second(void) { return present ? present[1].act(4) : -2; }
int second_none(void) { return lacking ? lacking[1].act(4) : -2; }
/* in a static, whose initializer has no code: the C shim holds it */
static const struct step *const at[] = { present, 0 }, *const at_none = lacking;
int held(int i) { return at[i] ? at[i]->code : -4; }
int held_none(void) { return at_none ? at_none->code : -4; }

/* a number, read and written */
extern int gauge __attribute__((weak));
extern int gauge_none __attribute__((weak));
int turn(int by) { if (!&gauge) return -3; gauge += by; return gauge; }
int turn_none(int by) { if (!&gauge_none) return -3; gauge_none += by; return gauge_none; }

/* one whose type is not known here, and one declared in a block */
extern struct sealed box __attribute__((weak));
extern struct sealed box_none __attribute__((weak));
int boxes(void) { return (&box != 0) * 2 + (&box_none != 0); }
int inner(void) { extern const char tag[] __attribute__((weak)), tag_none[] __attribute__((weak)); return (tag ? tag[1] : '-') * 1000 + (tag_none ? tag_none[1] : '-'); }

/* a function: tested, called, given on, compared; one of `...` only tested */
extern int hook(int v) __attribute__((weak));
extern int hook_none(int v) __attribute__((weak));
extern int say(const char *, ...) __attribute__((weak));
extern int say_none(const char *, ...) __attribute__((weak));
int ask(int v) { return hook ? hook(v) : v + 1; }
int ask_none(int v) { return hook_none ? hook_none(v) : v + 1; }
int straight(int v) { return hook(v) - hook(v + 1); }
int (*choose(int k))(int) { return k ? hook : hook_none; }
int is_hook(int (*f)(int)) { return (f == hook) * 2 + (f == hook_none); }
int says(void) { return (say != 0) * 2 + (say_none != 0); }

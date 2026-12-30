/* K3 (doc/core/SPEC.md §15.52): a weak second name of an object, used by the unit in its place: a default another unit may replace. One name
   alone is used, or the object is const. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-weak-object.main.c, which replaces two of them. Arbace's own, EPL-1.0. */
/* c2r-mutant: alias-alone */
/* written through the weak name alone; its first declaration has no size */
static long stock[3] = { 20, 40, 80 };
extern long shelf[];
extern __typeof__(stock) shelf __attribute__((__weak__, __alias__("stock")));
long take(int i, long n) { shelf[i] -= n; return shelf[i] + shelf[2]; }
/* a structure, the harness's in its place */
struct limits { int low, high; };
static struct limits usual = { -5, 5 };
extern struct limits bounds __attribute__((__weak__, __alias__("usual")));
int inside(int v) { if (v == bounds.high) bounds.high++; return v >= bounds.low && v <= bounds.high; }
/* const: a text and a number, each the default of two names, one of them replaced */
static const char *const mute = "none";
extern const char *const greeting __attribute__((__weak__, __alias__("mute")));
extern const char *const parting __attribute__((__weak__, __alias__("mute")));
int letter(int k, int i) { return (k ? greeting : parting)[i]; }
static const int dozen = 12;
extern const int eggs __attribute__((__weak__, __alias__("dozen")));
const int *box(void) { return &eggs; }
int boxes(int n) { return n / eggs; }

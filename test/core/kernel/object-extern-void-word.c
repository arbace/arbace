/* An object declared of type void (GNU's; a linker's mark, doc/core/SPEC.md §15.57): no value and no size, an address alone, in a function, in a static's initializer and
   as a number. Judged against gcc's object of this file, linked with object-extern-void-word.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: opaque-void */
typedef unsigned long word;
extern const void shelf_from, shelf_to;
extern void spare;
extern volatile const void lamp;
word long_is(void) { return (word)&shelf_to - (word)&shelf_from; }
int on_it(const char *p) { return p >= (const char *)&shelf_from && p < (const char *)&shelf_to; }
int first(void) { return *(const int *)&shelf_from; }
void fill(int v) { *(int *)&spare = v; }
static const void *const ends[2] = { &shelf_from, &shelf_to };
static word numbers[2] = { (word)&spare + 4 };
int found(const void *p) { return p == ends[0] ? 1 : p == ends[1] ? 2 : (word)p + 4 == numbers[0] ? 3 : p == (const void *)&lamp ? 4 : 0; }

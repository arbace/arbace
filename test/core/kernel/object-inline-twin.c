/* A function with two bodies, a header's first, `extern inline` of GNU's attribute gnu_inline, and the file's own after it (doc/core/SPEC.md §15.55): gcc 15.2 takes the file's for every call, the one that stands before it too, and always_inline goes with the body it stood at. c2r marked both definitions by the one name with the later one's
   answers, so that the text had the file's function twice, and as `cast` asks for the address it returns to, the two entries were one name too, which rustc refused. The header's body here would hand the pattern itself back and shout where the pattern is too small: nobody comes to it.
   Judged with object-inline-twin.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: inline-marked */
struct mould { unsigned long bytes; const char *pattern; };
void shout(const char *what, unsigned long bytes);
char *cast(const char *pattern, unsigned long bytes) __attribute__((__alloc_size__(2)));
/* (as a header has it) */
extern inline __attribute__((__gnu_inline__, __always_inline__)) char *cast(const char *pattern, unsigned long bytes) {
  if (__builtin_dynamic_object_size(pattern, 1) < bytes) shout(pattern, bytes);
  return (char *)pattern;
}
char *melt(const void *asked_by, unsigned long bytes) __attribute__((__alloc_size__(2)));
char *ladle(unsigned long bytes);
static inline __attribute__((__always_inline__)) char *iron_for(const void *asked_by, unsigned long bytes) { return __builtin_constant_p(bytes) ? ladle(bytes) : melt(asked_by, bytes); }
void pour(char *, const char *, unsigned long);

char *bell(void) { static const char pattern[5] = "ding!"; return cast(pattern, sizeof pattern); }
char *row_of(const struct mould *m, int many) { char *first = 0; while (many-- > 0) first = cast(m[many].pattern, m[many].bytes); return first; }

/* (the file's: both sides of a thing, the second one the first's mirror) */
char *cast(const char *pattern, unsigned long bytes) {
  char *sides = iron_for(__builtin_return_address(0), 2 * bytes);
  if (sides) {
    if (__builtin_dynamic_object_size(sides, 1) < 2 * bytes) shout("too little iron", bytes);
    for (unsigned long k = 0; k < bytes; k++) sides[bytes + k] = pattern[bytes - 1 - k];
    pour(sides, pattern, bytes);
  }
  return sides;
}
char *(*const founder)(const char *, unsigned long) = cast;
/* (the same function by a second name for its symbol) */
extern char *cast_again(const char *pattern, unsigned long bytes) __asm__("cast") __attribute__((__alloc_size__(2)));
char *half(const struct mould *m) { return cast_again(m->pattern, m->bytes / 2); }

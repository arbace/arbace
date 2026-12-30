/* object-variadic-hook.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef int (*proclaim)(void *, const char *, va_list);
struct crier { int day; proclaim how; void (*shout)(va_list *, int); };
int cried(struct crier *, void *, const char *, ...), handed(int, void *, const char *, va_list), chosen(int, void *, const char *, va_list), twice(struct crier *, void *, const char *, ...), is_loud(const struct crier *), lent(int);
void hire(struct crier *, int);
int by_harness(void *square, const char *text, va_list words) { int a = va_arg(words, int); *(int *)square -= a; return a * 1000 + (int)text[0]; }
void note(const char *text, long n) { printf("note %s %ld\n", text, n); }
int with(proclaim p, const char *text, ...) { va_list w; int s = 7, r; va_start(w, text); r = p(&s, text, w); va_end(w); return r * 10 + s; }
static int hand(int which, int day, void *square, const char *text, ...) { va_list w; int r; va_start(w, text); r = which ? handed(day, square, text, w) : chosen(day, square, text, w); va_end(w); return r; }
static int nine(void *square, const char *text, va_list w) { (void)square; (void)text; int r = 0; for (int i = 0; i < 9; i++) r = r * 3 + va_arg(w, int); return r; }
int main(void) {
  struct crier c; int square = 1;
  for (int day = 0; day < 3; day++) {
    hire(&c, day);
    printf("%d loud %d\n", day, is_loud(&c));
    printf("cried %d", cried(&c, &square, "ildi", 3, 40L, 1.25, 5)); printf(" square %d\n", square);
    printf("handed %d", hand(1, day, &square, "iiiiiiii", 1, 2, 3, 4, 5, 6, 7, 8)); printf(" square %d\n", square);
    printf("chosen %d\n", hand(0, day, &square, "ii", 9, 10));
    printf("twice %d\n", twice(&c, &square, "iiii", 1, 2, 3, 4));
  }
  c.how = nine; printf("nine %d\n", cried(&c, &square, "", 1, 2, 0, 1, 2, 0, 1, 2, 0));
  printf("lent %d\n", lent(6));
  return 0;
}

/* A function that takes a va_list, by a pointer (doc/core/SPEC.md §15.65): its address in a structure, an array and a call, called through each with a list begun here, one handed on, a copy, one used in part before.
   A town crier hands a proclamation to whoever proclaims that day. Written from that idea alone, judged with object-variadic-hook.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: fnp-va */
typedef __builtin_va_list va_list;
typedef int (*proclaim)(void *square, const char *text, va_list words);
struct crier { int day; proclaim how; void (*shout)(va_list *, int); };
extern int by_harness(void *, const char *, va_list);
extern void note(const char *, long);
static int aloud(void *square, const char *text, va_list words) {
  int sum = 0;
  for (; *text; text++) sum += *text == 'l' ? (int)__builtin_va_arg(words, long) : *text == 'd' ? (int)(4 * __builtin_va_arg(words, double)) : __builtin_va_arg(words, int);
  *(int *)square += sum;
  return sum;
}
static int whispered(void *square, const char *text, va_list words) { note(text, __builtin_va_arg(words, int)); return -1; }
static void skip(va_list *words, int n) { while (n--) (void)__builtin_va_arg(*words, int); }
static const proclaim days[3] = { aloud, whispered, by_harness };
/* through a member, a list begun here */
int cried(struct crier *c, void *square, const char *text, ...) {
  va_list words; int r;
  __builtin_va_start(words, text);
  r = c->how(square, text, words);
  __builtin_va_end(words);
  return r;
}
/* a list handed on, by an array's element or by what a question chooses */
int handed(int day, void *square, const char *text, va_list words) { return days[day % 3](square, text, words); }
int chosen(int loud, void *square, const char *text, va_list words) { proclaim p = loud ? aloud : whispered; return p ? p(square, text, words) : 0; }
/* a copy that is read twice, a list some of which was read, a pointer to a list by a pointer */
int twice(struct crier *c, void *square, const char *text, ...) {
  va_list words, again; int a, b;
  __builtin_va_start(words, text);
  __builtin_va_copy(again, words);
  a = c->how(square, text, words);
  c->shout(&again, 2);
  b = c->how(square, text + 2, again);
  __builtin_va_end(again);
  __builtin_va_end(words);
  return a * 100 + b;
}
void hire(struct crier *c, int day) { c->day = day; c->how = day == 2 ? by_harness : day ? whispered : aloud; c->shout = skip; }
int is_loud(const struct crier *c) { return c->how == aloud; }
/* a function given as an argument */
extern int with(proclaim, const char *text, ...);
int lent(int n) { return with(aloud, "iild", n, n + 1, 1L << 5, 2.5); }

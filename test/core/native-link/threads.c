/* Our own writing: a program with thread-local objects, for x86-64's native-link: the template found by the program headers, and a block of it made as a start code makes the first
 * thread's: its end, a multiple of its alignment, is where the thread's pointer points. */
extern void put(const char *text, long n);
extern void threads(void *pointer);
static _Thread_local int first = 41; _Thread_local char zero[100]; static _Thread_local _Alignas(64) long lined = 7; extern _Thread_local int other;
static _Thread_local int later; static _Thread_local int later = 3; static _Thread_local int later; _Thread_local int twice; _Thread_local int twice;
static char block[1024] __attribute__((aligned(64)));
static void say(const char *what, long v) {
  char b[64]; int n = 0, k = 40; unsigned long u = v;
  while (*what) b[n++] = *what++;
  b[n++] = ' '; do b[k++] = '0' + u % 10; while (u /= 10); while (k > 40) b[n++] = b[--k]; b[n++] = '\n'; put(b, n);
}
int run(long *sp) {
  long *v = sp + 1 + *sp + 1; while (*v) v++;
  const char *at = 0; long n = 0, seen = 0;
  for (v++; *v; v += 2) { if (*v == 3) at = (const char *) v[1]; if (*v == 5) n = v[1]; }
  for (long i = 0; i < n; i++) {
    const long *h = (const long *) (at + 56 * i); if (*(const int *) h != 7) continue;
    long file = h[4], size = h[5], al = h[6], room = (size + al - 1) & -al; char *tp = block + 512 + 64 * 4;
    for (long j = 0; j < file; j++) (tp - room)[j] = ((const char *) h[2])[j];
    *(void **) tp = tp; threads(tp); seen++;
    first++; zero[99] = 3; lined += first; other *= 2;
    say("thread", first); say("zeros", zero[98] + zero[99]); say("lined", lined); say("apart", (long) &lined & 63); say("other", other); say("later", later += twice++); say("inside", (char *) &first >= tp - room && (char *) &zero[100] <= tp);
  }
  return seen == 1 ? 7 : 1;
}

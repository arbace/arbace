/* A recursion deeper than the native calls' arena held before native-calls-1223 (doc/core/SPEC.md §60; BACKEND-PILOT.md §15):
   8 MiB, about 19,000 frames of 55 words, fewer of more; past it every further call was the evaluator's step. down recurses
   200,000 deep through a pointer, ddown by direct calls, each under ci's MaxDepth (1<<18). A C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-deep.nodes, raised into native-deep.core (arbace.kernel.cstruct/flat-text, unit name
   native-deep); its output through write(2). bin/core-kernel native-sample runs it natively against the evaluator and
   native-deep.out, its calls' steps held to its row. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static long down(long n);
static long (*fp)(long) = down;
/* its frame's slots hold a few values live across the call, so that a frame is more than the record */
static long down(long n) {
  long a = n * 3, b = n ^ 0x55, c = n + 7;
  return n ? (fp(n - 1) + (a ^ b) - c) % 1000003 : 0;
}
static long ddown(long n) {
  long a = n * 5, b = n ^ 0x33;
  return n ? (ddown(n - 1) + (a ^ b)) % 999983 : 0;
}
int main(void) {
  say("p200000", fp(200000));
  say("d200000", ddown(200000));
  say("p100", fp(100));
  return 7;
}

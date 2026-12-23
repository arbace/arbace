/* native-calls-1223 (SPEC.md §60, the review's NC1): a run that never recurses deeply: one native call, then 400,000 calls through a
   pointer of another type, each always the evaluator's step and a frame of Go's heap. Its peak resident memory must not hold the
   native frames' arena of 128 MiB as Go's live heap (which doubled the collector's goal past it: 141 MB against 47) */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static double dsq(double x) { return x * x; }
static long one(long a) { return a + 1; }
int main(void) {
  long (*o)(long) = (long (*)(long))dsq;
  unsigned long h = one(1);
  for (long i = 0; i < 400000; i++) h = h * 31 + (unsigned long)o(i);
  say("churn", h);
  return 0;
}

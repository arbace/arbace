extern int printf(const char *, ...);
typedef unsigned long u64;
unsigned notes = 1;
int commas(int *), loops(int *), heres(int), further(int), nevers(int), sections(int), attic(int *), others(int), everybody(int), rooms(int);
u64 pairs(u64), memories(u64), wides(u64);
int note(int a) { notes = notes * 5 + a; return notes & 0xffff; }
int main(void) {
  int i, k;
  for (i = 0; i < 7; i++) {
    int p[5] = {i, i * 3 % 5, 4 - i % 4, i & 1, 2}, q[5] = {5 + i, 1, 4, 2, i % 5}, r[5] = {2, i, 4, 1, 3};
    k = commas(p); printf("%d %u", k, notes); k = loops(q); printf(" %d %u", k, notes); k = attic(r); printf(" %d %u |", k, notes);
    for (k = 0; k < 5; k++) printf(" %d %d %d", p[k], q[k], r[k]);
    printf("\n%lx %lx", pairs(i * 3), memories(i * 77777777777ul)); printf(" %lx", wides(i * 0x123456789abcdefull));
    k = further(i); printf(" %d %d %u %d", heres(i), k, notes, nevers(i)); printf(" %d %d %d %d\n", sections(i), others(i), everybody(i), rooms(i * 5));
  }
  return 0;
}

/* object-auto-outer's calls */
int printf(const char *, ...);
int file(int), local(int), place(int), inner(int), loop(int), again(int), held(int), arm(int), row(int), size(int); long bump(int), whole(int), param(int);
void out(long v) { printf(" %ld", v); }
int main(void) {
  for (int i = 0; i < 3; i++) {
    printf("%d %ld %ld", file(i), bump(i), whole(i)); printf(" = %ld", param(i)); printf(" = %d", local(i)); printf(" = %d", place(i));
    printf(" = %d", inner(i)); printf(" = %d", loop(i)); printf(" = %d", again(i)); printf(" = %d", held(i)); printf(" = %d", arm(i));
    printf(" = %d", row(i)); printf(" = %d\n", size(i));
  }
  return 0;
}

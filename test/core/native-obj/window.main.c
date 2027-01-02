extern int printf(const char *, ...);
unsigned notes = 77;
int straight(int), label(int), fault(int), round_(int), arms(int), plain(int), turns(int), wide(int), never(int);
int main(void) {
  int i;
  for (i = 0; i < 12; i++) { notes = notes * 5 + i; printf("%d %d %d %d", straight(i), label(i), fault(i), round_(i)); printf(" %d %d %d %d %d\n", arms(i), plain(i), turns(i), wide(i), never(i)); }
  return 0;
}

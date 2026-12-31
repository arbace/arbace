/* two files and a header for bin/ci nodes --units (bin/lib/core/native-exe-missing): b.c alone reads size.h, found under far/ */
extern int rows(void);
extern int weight(int) __attribute__((weak));
static const short steps[4] = {1, 2, 4, 8};
int main(void) {
  int s = 0;
  for (int i = 0; i < rows(); i++) s += steps[i & 3];
  return weight ? weight(s) : s;
}

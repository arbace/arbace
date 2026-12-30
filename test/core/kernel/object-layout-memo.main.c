/* object-layout-memo's calls */
int printf(const char *, ...);
int twice(int), again(int), plain(int);
void out(long v) { printf(" %ld", v); }
int main(void) {
  for (int i = 0; i < 3; i++) printf(" = %d %d %d\n", twice(i), again(i), plain(i));
  return 0;
}

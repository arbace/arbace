/* object-auto-hidden's calls */
int printf(const char *, ...);
int once(int), beside(int), other(int), block(int); long thrice(long);
int main(void) {
  for (int i = -3; i < 9; i += 5) printf("%d %d %ld %d %d\n", once(i), beside(i), thrice(i), other(i + 65536), block(i));
  return 0;
}

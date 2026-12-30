/* object-left-rounds's calls */
int printf(const char *, ...);
int first(int), second(int), third(int), fourth(int), fifth(int);
int main(void) {
  for (int i = 0; i < 3; i++) printf("%d %d %d %d %d\n", first(i), second(i), third(i), fourth(i), fifth(i));
  return 0;
}

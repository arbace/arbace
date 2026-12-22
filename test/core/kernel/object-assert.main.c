int printf(const char *, ...);
unsigned rate(unsigned);
int main(void) {
  printf("%u %u\n", rate(50), rate(115200));
  return 0;
}

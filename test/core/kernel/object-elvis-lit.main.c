/* object-elvis-lit's calls */
int printf(const char *, ...);
int scaled(int, int); unsigned long far(unsigned long, unsigned long); unsigned less(unsigned, unsigned); long neg(long, long); int plain(int);
int main(void) {
  printf("%d %d %lu %u %u %ld %d\n", scaled(3, 2), scaled(3, 1 << 27), far(1, 0x1000001UL), less(2, 5), less(9, 5), neg(4, -6), plain(1));
  return 0;
}

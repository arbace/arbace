/* Beside object-bytes-stowed.c: `dragged_back` is run inside its block alone, for in front of it the two differ and the row says so. */
typedef unsigned long size;
int printf(const char *, ...);
static long yard[16];
void *ground(size n) { return n > sizeof yard ? 0 : yard; }
void told(int who, long all, long part) { printf("%d %ld %ld\n", who, all, part); }
void stowed(size), dragged(size, int), dragged_back(size, int), dragged_out(int), turned(int);
struct tram;
struct depot { struct tram *in; int asked; };
void fares_told(struct depot *, unsigned);
int main(void) {
  static struct { int line; unsigned short seats; int fares[7]; } six = { 6, 7, { 10, 20, 30, 40, 50, 60, 70 } };
  struct depot d = { (struct tram *)&six, 0 };
  fares_told(&d, 2);
  six.seats = 5;
  fares_told(&d, 7);
  told(22, d.asked, 0);
  stowed(5); dragged(40, 2); dragged(40, -2); dragged_back(40, 9); dragged_out(3); turned(0);
  return 0;
}

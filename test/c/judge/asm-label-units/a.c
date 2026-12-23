/* a.c and b.c, linked: asm labels across two units (gcc 15.2 at -O0 and -O2: status 0). Each unit names one symbol its own way. */
int one(int) __asm__("shared_fn");
int obj __asm__("shared_obj");
extern int swap_a(void) __asm__("swap_b"), swap_b(void) __asm__("swap_a");
int sq(int) __asm__("tag_sq");
extern int only_here;
int main(void) {
  obj = 4;
  int r = one(2);
  if (r != 2 + 40 - 1 || obj != 40) return 1;
  if (swap_a() != 2 || swap_b() != 1) return 2;
  if (sq(6) != 37) return 3;
  return only_here != 9;
}

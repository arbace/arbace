struct F { int n; int d[]; };
union U { struct F f; long l; };
static union U u = { .f = { 1, { 2, 3, 4, 5 } } };
static int after = 77;
struct G { char c; char s[]; };
static struct G g = { 'x', "abcdefghij" };
static struct G g2 = { .s = { [9] = 'z' }, 'y' };
static int after2 = 88;
int main(void) {
  int r = 0;
  if (u.f.d[3] != 5) r |= 1;
  if (after != 77 || after2 != 88) r |= 2;
  if (g.s[9] != 'j' || g.s[10] != 0) r |= 4;
  if (g2.s[9] != 'z' || g2.c != 'y') r |= 8;
  u.f.d[3] = 9; g.s[10] = 1; g2.s[9] = 2;
  if (after != 77 || after2 != 88) r |= 16;
  return r;
}

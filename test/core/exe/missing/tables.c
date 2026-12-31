/* Constant tables of every width, written over one another, beside what is no constant (an address, a string, a bit-field, a double, an object a thread has
   its own of): native-exe holds the first as bytes and runs the others' stores at the start. Each part's sum is counted by hand; status 0, or the part that is wrong. */
enum { N = 6 };
static const signed char sc[N] = { -1, 2, -128, 127, 300 - 256, 0 };
static const unsigned char uc[N] = { 255, 1, 2, [4] = 9 };
static short sh[N] = { -2, 32767, -32768, 1 };
static const unsigned short us[3] = { 65535, 256, 1 };
static int in[8] = { [0 ... 7] = 5, [1] = 9, [6 ... 7] = -7 };
static const unsigned long long ul[3] = { 0x8000000000000001ull, 0xffffffffffffffffull, 0x0102030405060708ull };
static long lo[2] = { -1, 1L << 40 };
static struct { char c; int i; short s[2]; long l; } st[2] = { { 'a', -1, { 2, -3 }, 4 }, { .l = 1, .s = { [1] = 7 } } };
static int *const at[3] = { &in[1], 0, &in[6] };
static const char *word = "word";
static char text[8] = "abc";
static struct { unsigned a : 3, b : 5; int c; } bits = { 5, 17, 6 };
static double fl[2] = { 1.5, -2.0 };
static _Thread_local int own[2] = { 40, 2 };
static _Bool yes[2] = { 7, 0 };
static unsigned big[3000] = { [2999] = 3 };
int main(void) {
  long s = 0;
  for (int i = 0; i < N; i++) s += sc[i];
  if (s != 44) return 1;
  s = 0; for (int i = 0; i < N; i++) s += uc[i];
  if (s != 267) return 2;
  if (sh[0] != -2 || sh[1] != 32767 || sh[2] != -32768 || sh[3] != 1 || sh[4] || sh[5]) return 3;
  if (us[0] != 65535 || us[1] != 256 || us[2] != 1) return 4;
  s = 0; for (int i = 0; i < 8; i++) s = s * 10 + in[i];
  if (s != 59555423) return 5;
  if (ul[0] != 1ull + (1ull << 63) || ul[1] + 1 || (ul[2] >> 8) != 0x01020304050607ull) return 6;
  if (lo[0] != -1 || lo[1] >> 40 != 1) return 7;
  if (st[0].c != 'a' || st[0].i != -1 || st[0].s[0] != 2 || st[0].s[1] != -3 || st[0].l != 4 || st[1].c || st[1].i || st[1].s[0] || st[1].s[1] != 7 || st[1].l != 1) return 8;
  if (*at[0] != 9 || at[1] || *at[2] != -7) return 9;
  if (word[3] != 'd' || text[2] != 'c' || text[3] || text[7]) return 10;
  if (bits.a != 5 || bits.b != 17 || bits.c != 6) return 11;
  if (fl[0] != 1.5 || fl[1] != -2.0) return 12;
  if (own[0] + own[1] != 42) return 13;
  if (yes[0] != 1 || yes[1]) return 14;
  if (big[2999] != 3 || big[0] || big[2998]) return 15;
  in[1] = 1; sh[0] = 3; big[0] = 1; own[0]++;
  return in[1] + sh[0] + (int)big[0] + own[0] == 46 ? 0 : 16;
}

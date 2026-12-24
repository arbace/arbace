// a packed bit-field of a char type that crosses its byte: its value and its neighbours, beside zeros and beside ones (c-silent-3-1223: the
// bits past the first byte were lost)
extern "C" int printf(const char *, ...); extern "C" void *memset(void *, int, unsigned long);
struct __attribute__((packed)) C1 { char a:3; char b:7; unsigned char c:7; char d; };
static void show(const char *n, C1 &s) { const unsigned char *p = (const unsigned char *)&s; printf("%s", n); for (unsigned i = 0; i < sizeof s; i++) printf(" %02x", p[i]); printf("\n"); }
int main() {
  for (int f = 0; f < 256; f += 255) {
    C1 s; memset(&s, f, sizeof s); s.b = 0x55; printf("%d %d ", (int)sizeof s, s.b); show("C1", s); s.c = 0x2a; printf("%d ", s.c); show("C1", s); s.a = 2; show("C1", s);
  }
}

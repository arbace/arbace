/* Our own writing (knative-1226): memory, widths, dead arms, copies, a sort. An undefined name in the object is a fault of the build: an
 * assertion's call stands in an arm no run takes.
 * nobj-mutant: branch:heap:1
 * nobj-mutant: branch:find:0
 * nobj-no-undef: never_built
 */
typedef unsigned long size_t;
extern void never_built(void);
#define SURE(c) ((c) ? (void) 0 : never_built())
struct rec { int key; char text[20]; };
struct big { struct rec r[9]; long n; };
void *copy(void *d, const void *s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
size_t length(const char *s) { const char *p = s; while (*p) p++; return p - s; }
int find(const char *s, int c) { int i; for (i = 0; s[i]; i++) if (s[i] == (char)c) return i; return -1; }
static void exchange(char *a, char *b, size_t n) { while (n--) { char c = *a; *a++ = *b; *b++ = c; } }
/* the elements from `top` on are in order, each before its two at 2n + 1 and 2n + 2; when all are, the first goes to the end, `left` by `left` */
void heap(void *base, size_t num, size_t size, int (*cmp)(const void *, const void *))
{
	char *v = base; size_t left = num, top = num / 2, at, kid;
	SURE(sizeof(size_t) == sizeof(base));
	while (left > 1) {
		if (top) top--;
		else exchange(v, v + --left * size, size);
		for (at = top; (kid = 2 * at + 1) < left; at = kid) {
			if (kid + 1 < left && cmp(v + kid * size, v + (kid + 1) * size) < 0) kid++;
			if (cmp(v + at * size, v + kid * size) >= 0) break;
			exchange(v + at * size, v + kid * size, size);
		}
	}
}
int records(int v)
{
	struct rec x = { v, "hello" }, y;
	struct big one, two;
	int i;
	y = x; y.text[v & 7] = 4;
	for (i = 0; i < 9; i++) { one.r[i] = y; one.r[i].key += i; }
	one.n = 5; two = one; two.r[8].text[19] = 1;
	__builtin_memset(&one, 0x11, sizeof one);
	return y.text[1] + two.r[7].key + two.r[v & 7].text[v & 7] + (int)two.n + one.r[3].key + (int)sizeof(two);
}
unsigned long bits(unsigned long x, int s)
{
	unsigned int w = (unsigned int)x; signed char c = (signed char)x; unsigned short h = (unsigned short)(x >> s);
	SURE(__builtin_offsetof(struct rec, text) == 4);
	x = (x << (s & 63)) | (x >> (-s & 63));
	x += __builtin_popcountl(x) + __builtin_clz(w | 1) + __builtin_ctzl(x | 0x100) + c * h;
	x ^= __builtin_bswap32(w); x -= (unsigned long)((long)x >> 7) / 13 + x % 1000003 + (w / 7u) * (w % 5u) + (int)w / -3;
	return ~x;
}
unsigned int fields(unsigned int v) { struct { unsigned int a:3, b:7; int c:9; unsigned int d:13; } f = { v, v >> 2, (int)v >> 3, v >> 9 }; f.b++; f.c -= 200; return f.a + f.b * 3 + (unsigned int)f.c * 5 + f.d; }

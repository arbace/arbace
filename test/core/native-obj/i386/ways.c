/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-regparm
   Control, calls and memory for i386 (k16-1227): loops, switches, labels, conditions with calls in them, arguments past the registers, pointers to
   functions, objects in the frame, copies. Own code. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long size_t;
void *memcpy (void *, const void *, size_t), *memset (void *, int, size_t);
extern int note (int, int, int, int, int);
size_t first_word (const char *s) { const char *p = s; while (*p && *p != ' ') p++; return p - s; }
int parted (const char *a, const char *b, size_t n) { size_t i = 0; for (; i < n && a[i]; i++) if (a[i] != b[i]) return (int) i * 1000 + (u8) a[i] - (u8) b[i]; return -(int) i; }
int pick (int k)
{
	switch (k) {
	case 0: return 10;
	case 1: case 2: k += 5; /* fall through */
	case 3: k *= 2; break;
	case 10 ... 20: return k - 10;
	case -3: return -k;
	case 0x7fffffff: return 1;
	default: if (k & 1) return note (k, 1, 2, 3, 4);
	}
	return k;
}
u32 pick8 (u8 c) { switch (c) { case 'a' ... 'f': return c - 'a' + 10; case '0' ... '9': return c - '0'; case 255: return 99; } return 16; }
int again (int n)
{
	int tries = 0;
retry:
	if (note (n, tries, 0, 0, 0) > 40 && tries < 3) { tries++; n -= 9; goto retry; }
	do { if (n == 3) continue; if (n > 100) break; tries += n; } while (--n > 0);
	return tries;
}
static __attribute__ ((noinline)) int through (int (*f) (int, int, int, int, int), int a, int b) { return f (a, b, a + b, a - b, a * b) + f (b, a, 0, 1, 2); }
int around (int a, int b) { return through (note, a, b); }
struct item { u16 kind; u8 name[6]; u32 at; const struct item *next; };
int sum (const struct item *p) { int n = 0; for (; p; p = p->next) n += p->kind * 3 + p->name[2] + p->at; return n; }
int frame (int n)
{
	int a[8]; struct item s[2]; char t[37];
	for (int i = 0; i < 8; i++) a[i] = n * i;
	memset (t, n, sizeof t); s[0].kind = n; s[0].at = 7; s[0].next = &s[1]; memcpy (s[0].name, t, 6);
	s[1] = s[0]; s[1].next = 0; s[1].at += a[n & 7]; t[n & 31]++;
	for (int i = 0; i < 37; i++) n += t[i] * i;
	return n + sum (s) + note (a[1], a[2], a[3], a[7], t[5]);
}
static int table[5][3]; u8 bytes[4] = { 1, 2, 3, 4 };
int cells (int i, int j, int v) { table[i][j] = v; table[i][j] += bytes[j]; bytes[j + 1]++; return table[i][2] + table[2][j] + bytes[i & 3]; }
int most (const int *p, int n) { int m = p[0]; while (--n) if (p[n] > m) m = p[n]; return m; }
int both (int a, int b) { return note (a, 0, 0, 0, 0) && (note (b, 1, 0, 0, 0) || a > b) ? a : !b; }
void swap (int *a, int *b) { int t = *a; *a = *b; *b = t; }
struct big { int v[20]; }; void copy (struct big *d, const struct big *s) { *d = *s; }
long far (long a, long b, long c, long d, u8 e, short f) { return a - b + c - d + e * f; }
int calls_far (int n) { return far (n, 2, 3, n, n + 250, -n) + far (1, n, n, 4, 5, n * 9999); }

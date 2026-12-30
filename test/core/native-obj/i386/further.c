/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-variadic
   Further arguments for i386 (k16-1227): all of such a function's on the stack, whatever -mregparm says; a list is a pointer to them, copied and handed on. Own code. */
typedef __builtin_va_list va_list; typedef unsigned long long u64;
#define va_start(l, n) __builtin_va_start (l, n)
#define va_arg(l, t) __builtin_va_arg (l, t)
#define va_end(l) __builtin_va_end (l)
int sum (int n, ...) { va_list l; int s = 0; va_start (l, n); while (n--) s = s * 3 + va_arg (l, int); va_end (l); return s; }
static __attribute__ ((noinline)) char *digits (char *to, unsigned v, int base) { char t[12]; int n = 0; do t[n++] = "0123456789abcdef"[v % base]; while (v /= base); while (n) *to++ = t[--n]; return to; }
int vtext (char *to, const char *f, va_list l)
{
	char *s = to;
	for (; *f; f++) {
		if (*f != '%') { *s++ = *f; continue; }
		switch (*++f) {
		case 'd': { int v = va_arg (l, int); if (v < 0) { *s++ = '-'; v = -v; } s = digits (s, v, 10); break; }
		case 'x': s = digits (s, va_arg (l, unsigned), 16); break;
		case 'c': *s++ = (unsigned char) va_arg (l, int); break;
		case 's': { const char *p = va_arg (l, const char *); while (*p) *s++ = *p++; break; }
		case 'q': { u64 v = va_arg (l, u64); s = digits (s, v >> 32, 16); *s++ = ':'; s = digits (s, v, 16); break; }
		default: *s++ = *f;
		}
	}
	*s = 0; return s - to;
}
int text (char *to, const char *f, ...) { va_list l, m; int n; va_start (l, f); __builtin_va_copy (m, l); n = vtext (to, f, l); va_end (l); n += vtext (to + n, f, m); va_end (m); return n; }
int uses (char *b, int a, short c) { return text (b, "%d %x%c%s %q%%|", a, a, c, "word", 0x123456789abcdefULL) + sum (4, a, c, 3, 'x'); }

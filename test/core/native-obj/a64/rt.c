/* Our own writing (knative-1226): the start and the few functions of a C library that the fixtures' other sides call, on Linux's system calls
 * alone: a static program of arm64's that a64i runs. No floating formats. */
#include "stdio.h"
int main(void);
#ifdef RT_SYS /* (the machine's side of its own: no Linux below) */
extern long sys(long n, long a, long b, long c);
#else
static long sys(long n, long a, long b, long c)
{
	register long x8 __asm__("x8") = n, x0 __asm__("x0") = a, x1 __asm__("x1") = b, x2 __asm__("x2") = c;
	__asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2) : "memory", "cc");
	return x0;
}
#endif
static char out[4096]; static size_t used;
static void flush(void) { size_t at = 0; while (at < used) { long n = sys(64, 1, (long)(out + at), used - at); if (n <= 0) break; at += n; } used = 0; }
void exit(int s) { flush(); for (;;) sys(94, s, 0, 0); }
void abort(void) { exit(134); }
#ifndef RT_SYS
__asm__(".text\n.globl _start\n_start: mov x29, #0\nmov x30, #0\nbl start_c\n");
#endif
__attribute__((used)) void start_c(void) { exit(main()); }
int putchar(int c) { if (used == sizeof out) flush(); out[used++] = c; return (unsigned char)c; }
void *memcpy(void *d, const void *s, size_t n) { for (size_t i = 0; i < n; i++) ((volatile char *)d)[i] = ((const char *)s)[i]; return d; }
void *memset(void *d, int c, size_t n) { for (size_t i = 0; i < n; i++) ((volatile char *)d)[i] = c; return d; }
void *memmove(void *d, const void *s, size_t n) { if ((size_t)d - (size_t)s >= n) return memcpy(d, s, n); while (n--) ((volatile char *)d)[n] = ((const char *)s)[n]; return d; }
int memcmp(const void *a, const void *b, size_t n) { const unsigned char *x = a, *y = b; for (; n--; x++, y++) if (*x != *y) return *x - *y; return 0; }
size_t strlen(const char *s) { size_t n = 0; while (((const volatile char *)s)[n]) n++; return n; }
int strcmp(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *(const unsigned char *)a - *(const unsigned char *)b; }
int strncmp(const char *a, const char *b, size_t n) { while (n && *a && *a == *b) a++, b++, n--; return n ? *(const unsigned char *)a - *(const unsigned char *)b : 0; }
char *strchr(const char *s, int c) { for (;; s++) { if (*s == (char)c) return (char *)s; if (!*s) return 0; } }
char *strcpy(char *d, const char *s) { char *r = d; while ((*d++ = *s++)) ; return r; }
struct to { char *at; size_t room, n; };
static void put(struct to *t, char c) { if (!t->at) putchar(c); else if (t->n + 1 < t->room) t->at[t->n] = c; t->n++; }
static int format(struct to *t, const char *f, __builtin_va_list ap)
{
	for (; *f; f++) {
		int left = 0, zero = 0, plus = 0, alt = 0, width = 0, prec = -1, l = 0, n = 0, neg = 0; char buf[72]; const char *s; unsigned long v = 0;
		if (*f != '%') { put(t, *f); continue; }
		for (f++;; f++) { if (*f == '-') left = 1; else if (*f == '0') zero = 1; else if (*f == '+') plus = '+'; else if (*f == ' ') plus = ' '; else if (*f == '#') alt = 1; else break; }
		if (*f == '*') { width = __builtin_va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') width = width * 10 + *f++ - '0';
		if (*f == '.') { prec = 0; f++; if (*f == '*') { prec = __builtin_va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') prec = prec * 10 + *f++ - '0'; }
		for (;; f++) { if (*f == 'l') l++; else if (*f == 'z' || *f == 't' || *f == 'j') l = 2; else if (*f == 'h') l--; else break; }
		switch (*f) {
		case '%': put(t, '%'); continue;
		case 'c': buf[0] = __builtin_va_arg(ap, int); s = buf; n = 1; zero = 0; break;
		case 's': s = __builtin_va_arg(ap, const char *); if (!s) s = "(null)"; while ((prec < 0 || n < prec) && s[n]) n++; zero = 0; break;
		case 'p': l = 2; alt = 1; /* fall through */
		case 'd': case 'i': case 'u': case 'x': case 'X': case 'o': {
			char *e = buf + sizeof buf, *p = e; const char *digits = *f == 'X' ? "0123456789ABCDEF" : "0123456789abcdef"; int base = *f == 'x' || *f == 'X' || *f == 'p' ? 16 : *f == 'o' ? 8 : 10;
			if (*f == 'd' || *f == 'i') { long d = l > 0 ? __builtin_va_arg(ap, long) : __builtin_va_arg(ap, int); if (l == -1) d = (short)d; if (l < -1) d = (signed char)d; neg = d < 0 ? '-' : plus; v = d < 0 ? 0 - (unsigned long)d : d; }
			else { v = l > 0 ? __builtin_va_arg(ap, unsigned long) : __builtin_va_arg(ap, unsigned); if (l == -1) v = (unsigned short)v; if (l < -1) v = (unsigned char)v; }
			unsigned long w = v;
			while (w) { *--p = digits[w % base]; w /= base; }
			while (e - p < (prec < 0 ? 1 : prec)) *--p = '0';
			if (zero && !left && prec < 0) while (e - p + (neg != 0) + (alt && v && base == 16 ? 2 : 0) < width && e - p < 60) *--p = '0';
			if (alt && base == 16 && (v || *f == 'p')) { *--p = 'x'; *--p = '0'; }
			if (neg) *--p = neg;
			s = p; n = e - p; break; }
		default: exit(99); /* a format this library hasn't */
		}
		for (int i = n; !left && i < width; i++) put(t, ' ');
		for (int i = 0; i < n; i++) put(t, s[i]);
		for (int i = n; left && i < width; i++) put(t, ' ');
	}
	if (t->at && t->room) t->at[t->n < t->room ? t->n : t->room - 1] = 0;
	return t->n;
}
int vprintf(const char *f, __builtin_va_list ap) { struct to t = { 0 }; return format(&t, f, ap); }
int printf(const char *f, ...) { __builtin_va_list ap; __builtin_va_start(ap, f); int n = vprintf(f, ap); __builtin_va_end(ap); return n; }
int vsnprintf(char *b, size_t room, const char *f, __builtin_va_list ap) { char none; struct to t = { room ? b : &none, room }; return format(&t, f, ap); }
int snprintf(char *b, size_t room, const char *f, ...) { __builtin_va_list ap; __builtin_va_start(ap, f); int n = vsnprintf(b, room, f, ap); __builtin_va_end(ap); return n; }
int sprintf(char *b, const char *f, ...) { __builtin_va_list ap; __builtin_va_start(ap, f); int n = vsnprintf(b, ~0ul >> 1, f, ap); __builtin_va_end(ap); return n; }
int puts(const char *s) { return printf("%s\n", s); }

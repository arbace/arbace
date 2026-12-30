#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
typedef struct { struct { unsigned long bits; } e; } entry_t;
struct pair { unsigned a, b; } __attribute__((aligned(8)));
struct two { unsigned a, b; };
struct pad { unsigned a; unsigned short b; };
struct low { unsigned a, b; } __attribute__((packed));
struct b7 { unsigned char b[7]; };
struct s6 { unsigned short a, b, c; };
struct i3 { unsigned a, b, c; };
struct p2 { void *a, *b; };
struct l3 { unsigned long a, b, c; };
union word { unsigned long w; struct { unsigned short a, b, c, d; } s; };
struct hold { struct pair *p; };
struct bits { unsigned a : 20, b : 12; };
#define WHOLE(T, N) T get_##N(const volatile T *); void put_##N(volatile T *, T);
WHOLE(entry_t, entry) WHOLE(struct pair, pair) WHOLE(struct hold, hold) WHOLE(struct bits, bits) WHOLE(struct two, two)
WHOLE(struct pad, pad) WHOLE(struct low, low) WHOLE(struct b7, b7) WHOLE(struct s6, s6) WHOLE(struct i3, i3)
WHOLE(struct p2, p2) WHOLE(struct l3, l3) WHOLE(union word, word)
unsigned get_parts(volatile struct pair *); void flip(struct two *); void put_made(volatile struct pad *, unsigned); struct pair cast_pair(struct pair *);
#define TRY(T, N, ...) do { static unsigned char m[40]; T v = __VA_ARGS__, w; __builtin_memset(m, 0xee, 40); put_##N((T *) (m + 8), v); w = get_##N((T *) (m + 8)); \
  printf("%s", #N); for (int i = 6; i < 34; i++) printf(" %02x", m[i]); printf(" %d\n", __builtin_memcmp(&w, m + 8, sizeof w)); } while (0)
volatile int stop; static volatile int samples, torn; static struct two shared;
static void on(int s) { volatile struct two *p = &shared; if (p->a != p->b) torn++; if (++samples == 3000) stop = 1; }
int main(void) {
  entry_t e = { { 0x123456789abcdef0ul } }, f = { { 0 } }; struct pair a = { 3, 4 }, b = { 0, 0 }; struct hold h = { &a }, k = { 0 };
  struct bits x = { 0xabcde, 0x123 }, y = { 0, 0 };
  put_entry(&f, e); printf("%lx %lx\n", f.e.bits, get_entry(&f).e.bits);
  put_pair(&b, a); printf("%u %u %u\n", b.a, get_pair(&b).b, get_parts(&b));
  b = cast_pair(&a); printf("%u %u\n", b.a, b.b);
  put_hold(&k, h); printf("%d %u\n", get_hold(&k).p == &a, k.p->b);
  put_bits(&y, x); y = get_bits(&y); printf("%x %x\n", y.a, y.b);
  TRY(struct two, two, { 1, 2 }); TRY(struct low, low, { 3, 4 }); TRY(struct b7, b7, { { 1, 2, 3, 4, 5, 6, 7 } }); TRY(struct s6, s6, { 5, 6, 7 }); TRY(struct i3, i3, { 8, 9, 10 });
  TRY(struct l3, l3, { 11, 12, 13 }); TRY(union word, word, { .w = 0x1122334455667788ul }); TRY(struct p2, p2, { (void *) 0x1234, (void *) 0x5678 });
  struct pad r = { 7, 8 }, u = { 0, 0 }; put_pad(&u, r); r = get_pad(&u); printf("%u %u\n", r.a, r.b);
  __builtin_memset(&u, 0xee, sizeof u); put_made(&u, 5); printf("%u %u %lx\n", u.a, u.b, *(unsigned long *) &u);
  struct itimerval t = { { 0, 200 }, { 0, 200 } }, off = { { 0, 0 }, { 0, 0 } };
  signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0); flip(&shared); setitimer(ITIMER_REAL, &off, 0); printf("torn %d\n", torn);
  return 0;
}

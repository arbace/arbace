/* Our own writing (knative-1226, kclean-1227): a macro for objects of any size, whose arms for the other sizes are no code: left in, an arm's instruction is none of its operand's. */
typedef unsigned long ul; typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern void no_such_size(void) __attribute__((__error__("nothing turns the bytes of that")));
/* the bytes of X from the last to the first: each size has an instruction of its own */
#define TURNED(x) ({ __typeof__(x) t = (x); \
  switch (sizeof(t)) { \
  default: no_such_size(); break; \
  case sizeof(long): asm("bswapq %0" : "+r"(t)); break; \
  case sizeof(int): asm("bswapl %0" : "+r"(t)); break; \
  case sizeof(short): asm("xchgb %h0, %b0" : "+Q"(t)); break; \
  case sizeof(char): ; } \
  t; })
/* asked in a loop's condition, where a `break` is the macro's own: how often 3 is added until the turned number is under MOST */
#define rounds(t) int rounds_##t(t v, t most) { int n = 0; do { v += 3; if (++n > 500) break; } while (TURNED(v) >= most); return n; }
rounds(u8) rounds(u16) rounds(u32) rounds(ul)
ul turned(ul a, u32 b, u16 c, u8 d) { return TURNED(a) ^ TURNED(b) ^ TURNED(c) ^ TURNED(d); }
/* a locker goes to the next one if HAD has it now: who had it in truth, and beside that whether it changed hands; who came too late is counted */
int late;
int handed(u32 *locker, u32 had, u32 next) {
  _Bool done;
  asm volatile("lock; cmpxchgl %k3, %1" : "+a"(had), "+m"(*locker), "=@ccz"(done) : "r"(next) : "memory");
  return had * 10 + (done ? 1 : (late++, 0));
}
int kind(int x) { switch (2 + 1) { case 1: return x; case 3 ... 5: x++; case 6: return x * 2; default: return 9; } }
int none(int x) { switch (-1) { case 4: return x; } return x + 1; }
int past(int x) { switch (7u) { default: x += 5; case 8: x++; break; case 9: x = 0; } return x; }
/* the wind's force by its speed, asked from the storm down; a speed that is given must have a name */
extern void no_such_wind(void) __attribute__((__error__("a wind without a name")));
static inline __attribute__((__always_inline__)) int force(const _Bool given, long speed) {
  int f = 9;
  if (speed < 0 || speed > 88) { if (given) no_such_wind(); return -5; }
  if (speed < 75) f--;
  if (speed < 62) f = speed >= 50 ? 7 : 6;
  if (speed < 39) { f = 5; if (speed < 29) f -= 1 + (speed < 20); }
  return speed < 12 ? speed / 4 : f;
}
static inline __attribute__((__always_inline__)) int gusts(long speed, int k) { return force(1, speed * 3 / 2) * k; }
int winds(int k) { return force(1, 88) + 10 * gusts(40, k) + 100 * force(0, k) + 1000 * force(0, 300) + force(1, 0); }

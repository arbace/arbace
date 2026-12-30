/* Our own writing: the other side, its own quay and the fleets sent to dock. */
#include <stdio.h>
typedef unsigned long ul; typedef __int128 wide;
struct hull { wide keel; }; struct punt { _Alignas(16) long bow; long stern; }; struct raft { long log[2]; } __attribute__((__aligned__(16))); struct barge { long hold[3]; }; struct liner { _Alignas(16) long deck[4]; };
#define HERE static __attribute__((__noinline__))
#define NEXT(T) __builtin_va_arg(at, T)
HERE ul tide(ul h, ul x) { return (h ^ x) * 1099511628211ul + (h >> 29); }
HERE ul broad(ul h, wide w) { return tide(tide(h, (ul) w), (ul) (w >> 64)); }

/* i int, l long, w wide, h hull, p punt, r raft, b barge, n liner; + goes on with a copy of the list */
ul quay(const char *fleet, ...) {
  __builtin_va_list at, other; ul h = 77;
  __builtin_va_start(at, fleet);
  for (; *fleet; fleet++) switch (*fleet) {
    case 'i': h = tide(h, NEXT(int)); break;
    case 'l': h = tide(h, NEXT(long)); break;
    case 'w': h = broad(h, NEXT(wide)); break;
    case 'h': { struct hull s = NEXT(struct hull); h = broad(h, s.keel); break; }
    case 'p': { struct punt s = NEXT(struct punt); h = tide(tide(h, s.bow), s.stern); break; }
    case 'r': { struct raft s = NEXT(struct raft); h = tide(tide(h, s.log[0]), s.log[1]); break; }
    case 'b': { struct barge s = NEXT(struct barge); h = tide(tide(h, s.hold[0]), s.hold[2]); break; }
    case 'n': { struct liner s = NEXT(struct liner); h = tide(tide(h, s.deck[1]), s.deck[3]); break; }
    case '+': __builtin_va_copy(other, at); __builtin_va_end(at); __builtin_va_copy(at, other); __builtin_va_end(other); break; }
  __builtin_va_end(at); return h;
}


#define TWO(NAME, ...) ul NAME(__VA_ARGS__, ...), NAME##_two(__VA_ARGS__, ...)
TWO(three, int, int, int); TWO(six, int, int, int, int, int, int); TWO(seven, int, int, int, int, int, int, int); TWO(eight, int, int, int, int, int, int, int, int);
ul dock(const char *, ...); void depart(ul *);
static void show(ul x) { printf("%lx\n", x); }
int main(void) {
  wide w = ((wide) 11 << 64) + 12; struct hull h = { w * 3 }; struct punt p = { 21, 22 }; struct raft r = { { 31, 32 } }; struct barge b = { { 41, 42, 43 } }; struct liner n = { { 51, 52, 53, 54 } };
  show(dock("wi", w, 1)); show(dock("iiiiiwi", 1, 2, 3, 4, 5, w, 6)); show(dock("iiiiiiwi", 1, 2, 3, 4, 5, 6, w, 7)); show(dock("iiiiiiwil", 1, 2, 3, 4, 5, 6, w, 7, 8l));
  show(dock("iiiiiihl", 1, 2, 3, 4, 5, 6, h, 9l)); show(dock("liwi+hp+il", 1l, 2, w, 3, h, p, 4, 5l)); show(dock("iiiiiip+i+i", 1, 2, 3, 4, 5, 6, p, 7, 8));
  show(dock("iriri", 1, r, 2, r, 3)); show(dock("iiiiiirii", 1, 2, 3, 4, 5, 6, r, 7, 8)); show(dock("iiiiiinwi", 1, 2, 3, 4, 5, 6, n, w, 7)); show(dock("iiiiiiwb+iw", 1, 2, 3, 4, 5, 6, w, b, 7, w));
  show(three(1, 2, 3, w, 4)); show(three_two(1, 2, 3, p, 4l, 5)); show(six(1, 2, 3, 4, 5, 6, w, 7)); show(six_two(1, 2, 3, 4, 5, 6, p, 7l, 8));
  show(seven(1, 2, 3, 4, 5, 6, 7, w, 8)); show(seven_two(1, 2, 3, 4, 5, 6, 7, p, 8l, 9)); show(eight(1, 2, 3, 4, 5, 6, 7, 8, w, 9)); show(eight_two(1, 2, 3, 4, 5, 6, 7, 8, p, 9l, 10));
  ul away[11]; depart(away); for (int i = 0; i < 11; i++) show(away[i]);
  return 0;
}

/* Our own writing (va-arg-1228): boats of two berths that want an even one, among AAPCS64's variadic arguments. When one register is left such a boat goes
 * to the stack, and the register it passed over is lost to the next. A raft is aligned by its own attribute alone and takes any two berths.
 * dock reads a fleet in our object, quay in the other compiler's; each side sends fleets to the other's.
 * nobj-regs: body
 * nobj-mutant-arm64: va-skip
 * nobj-mutant-arm64: aggr-even
 */
typedef unsigned long ul; typedef __int128 wide;
struct hull { wide keel; }; struct punt { _Alignas(16) long bow; long stern; }; struct raft { long log[2]; } __attribute__((__aligned__(16))); struct barge { long hold[3]; }; struct liner { _Alignas(16) long deck[4]; };
#define HERE static __attribute__((__noinline__))
#define NEXT(T) __builtin_va_arg(at, T)
HERE ul tide(ul h, ul x) { return (h ^ x) * 1099511628211ul + (h >> 29); }
HERE ul broad(ul h, wide w) { return tide(tide(h, (ul) w), (ul) (w >> 64)); }

/* i int, l long, w wide, h hull, p punt, r raft, b barge, n liner; + goes on with a copy of the list */
ul dock(const char *fleet, ...) {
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

/* no loop: three to seven berths taken by name, a wide boat, then one or two small ones */
#define PIER(NAME, ...) ul NAME(__VA_ARGS__, ...) { __builtin_va_list at; __builtin_va_start(at, z); ul h = broad(z, NEXT(wide)); h = tide(h, NEXT(int)); __builtin_va_end(at); return h; } \
  ul NAME##_two(__VA_ARGS__, ...) { __builtin_va_list at; __builtin_va_start(at, z); struct punt s = NEXT(struct punt); ul h = tide(tide(z, s.bow), s.stern); h = tide(h, NEXT(long)); h = tide(h, NEXT(int)); __builtin_va_end(at); return h; }
PIER(three, int a, int b, int z)
PIER(six, int a, int b, int c, int d, int e, int z)
PIER(seven, int a, int b, int c, int d, int e, int f, int z)
PIER(eight, int a, int b, int c, int d, int e, int f, int g, int z)

ul quay(const char *, ...);
void depart(ul *to) {
  wide w = ((wide) 11 << 64) + 12; struct hull h = { w * 3 }; struct punt p = { 21, 22 }; struct raft r = { { 31, 32 } }; struct barge b = { { 41, 42, 43 } }; struct liner n = { { 51, 52, 53, 54 } };
  *to++ = quay("wi", w, 1); *to++ = quay("iiiiiwi", 1, 2, 3, 4, 5, w, 6); *to++ = quay("iiiiiiwi", 1, 2, 3, 4, 5, 6, w, 7); *to++ = quay("iiiiiiwil", 1, 2, 3, 4, 5, 6, w, 7, 8l);
  *to++ = quay("iiiiiihl", 1, 2, 3, 4, 5, 6, h, 9l); *to++ = quay("liwi+hp+il", 1l, 2, w, 3, h, p, 4, 5l); *to++ = quay("iiiiiip+i+i", 1, 2, 3, 4, 5, 6, p, 7, 8);
  *to++ = quay("iriri", 1, r, 2, r, 3); *to++ = quay("iiiiiirii", 1, 2, 3, 4, 5, 6, r, 7, 8); *to++ = quay("iiiiiinwi", 1, 2, 3, 4, 5, 6, n, w, 7); *to++ = quay("iiiiiiwb+iw", 1, 2, 3, 4, 5, 6, w, b, 7, w);
}

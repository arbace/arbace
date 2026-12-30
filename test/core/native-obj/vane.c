/* In a function that calls nothing, a value that two ways give and one place reads needs no place in the frame: a register that no caller expects anything of holds it (arm64's rule; amd64 has
   too few of them). Our own writing: a weather vane, its gusts and its points.
   nobj-with: --regs body --peep all
   nobj-mutant-arm64: regs-edges
   nobj-bytes-arm64: point 88
   nobj-bytes-arm64: swing 84 */
int point(unsigned char wind, unsigned char gust) { int turned = gust ? (wind & 6) == 2 : (wind & 9) != 0; if (!turned && wind != 'n' && wind != 's') return 0; return 1; }
long swing(long from, long to) { long way = from > to ? from - to : to - from; long back = way > 180 ? 360 - way : way; return back * 2 + (from & 1 ? to : from); }
long still(long a, long b, long c, long d) { long most = a > b ? a : b; long next = c > d ? c : d; long least = a > b ? b : a; return most > next ? most * 7 - least : next * 5 + least; }

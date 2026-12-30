/* Integers of 128 bits that are not in use together have one place in the frame; those that are, in a loop, a branch or beside an expression's own statements, have two.
   Our own writing: the water over a weir, gate by gate.
   nobj-with: --regs body --peep all --frame-max 480
   nobj-mutant-arm64: regs-wide-early */
typedef unsigned long u64; typedef unsigned __int128 u128; typedef __int128 s128;
extern void gauge(u64);
/* twelve products, one after the other */
u64 season(const u64 *day) {
  u64 h = 0;
  h ^= (u64) (((u128) day[0] * 3) >> 5); h += (u64) (((u128) day[1] * day[2]) >> 60); h ^= (u64) (((u128) day[3] * h) >> 7); h += (u64) (((u128) day[4] * 9 + h) >> 11);
  h ^= (u64) (((u128) day[5] * day[0]) >> 64); h += (u64) (((u128) day[6] * h) >> 3); h ^= (u64) (((u128) day[7] * day[1] - h) >> 33); h += (u64) (((u128) day[2] * h) >> 1);
  h ^= (u64) (((u128) day[3] * day[6]) >> 62); h += (u64) (((u128) day[4] * h) >> 13); h ^= (u64) (((u128) day[5] * h + day[7]) >> 40); h += (u64) (((u128) h * h) >> 64);
  return h; }
/* the sum is held through the loop, each gate's own part is not; a gate that is shut leaves by a branch */
u64 year(const u64 *w, const int *open, int n, u64 *high) {
  u128 all = 0, most = 0;
  for (int i = 0; i < n; i++) {
    u128 one = (u128) w[i] * w[i] + (u64) i;
    if (open[i] < 0) continue;
    if (one > most) { u128 was = most; most = one; one += was >> 1; }
    all += open[i] ? one : (u128) w[i] << open[i]; }
  *high = (u64) (all >> 64) ^ (u64) (most >> 64); return (u64) all - (u64) most; }
/* a value kept over a label that is come back to */
u64 again(u64 a, u64 b, int times) {
  u128 kept = (u128) a * b, step = (u128) b * 12345 + a; u64 h = 0;
more:;
  u128 now = kept + (u64) times * (u128) a + step; h += (u64) (now >> 17); { u128 x = (u128) h * 7, y = x + a, z = x ^ (y << 3), t = z + y * 5; h ^= (u64) (x >> 9) + (u64) (y >> 11) + (u64) (z >> 60) + (u64) t; }
  if (times-- > 0) goto more;
  return h ^ (u64) (kept >> 64) ^ (u64) kept; }
/* values asked by an expression's own statements, by a comparison and by both ways of a choice */
long level(long a, long b, int c) {
  s128 x = (s128) a * b, y = ({ s128 t = x - a; if (c) { s128 u = t * 3; gauge((u64) u); t += u; } t ^ x; }), z = x < y ? x + 5 : y * 2;
  s128 v = (s128) c * a; int below = v < z; gauge((u64) (z >> 2)); return (long) (z >> 61) + (long) (below ? v : x) + (x == y); }

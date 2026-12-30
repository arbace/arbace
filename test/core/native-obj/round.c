/* Two loops inside a loop, each left early before it has made the values it keeps in registers: a value made anew at every turn is neither loaded at a loop's start nor stored at its end,
   though the store of the one loop is what the load of the next would read; one that does pass from turn to turn, or from loop to loop, keeps its value. Our own writing: a watering plan. */
/* nobj-with: --regs body --peep rounds */
/* nobj-mutant: keep-round */
/* nobj-bytes: water 780 */
/* nobj-bytes-arm64: water 960 */
/* nobj-mutant: unread-past */
int next(int); extern int seen;
struct bed { int dry, size, last; };
int water(struct bed *b, int n) {
  int used = 0, round = 0;
  do {
    for (int i = 0; i < n; i++) { if (next(i) < 0) break; int need = b[i].size * next(round), more = next(need) + need; b[i].dry -= need; seen += more; used += need ^ more; next(more); b[i].last = need + more; }
    for (int i = n; i-- > 0;) { if (next(i) > 90) break; int left = b[i].dry + next(i), half = next(left) - left; b[i].dry = left; seen ^= half; used += half; next(half); b[i].last ^= left - half; }
  } while (next(used) % 5 && ++round < 6);
  return used;
}
int passed(struct bed *b, int n) {
  int from = 0, sum = 0, turn = 0;
  do {
    for (int i = 0; i < n; i++) { if (next(i) < 3) break; from = b[i].size + next(from); sum ^= next(sum) + from; }
    for (int i = 0; i < n; i++) { sum += next(i) * from; if (next(sum) & 8) break; from = next(from) - i; }
  } while (++turn < 4);
  return sum + from;
}

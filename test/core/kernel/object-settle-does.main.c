/* object-settle-does's calls */
int printf(const char *, ...);
int room(int), cut(int), turned(int), before(int), behind(int), pick(int), hint(int), cell(int), member(int), sums(int), turns(int), cases(int), chosen(int), judged(int), said(int), clocks(int), bits(int);
int note(int v) { printf(" n%d", v); return v; }
void out(int v) { printf(" %d", v); }
int main(void) {
  int (*const f[])(int) = { room, cut, turned, before, behind, pick, hint, cell, member, sums, turns, cases, chosen, judged, said, clocks, bits };
  for (unsigned k = 0; k < sizeof f / sizeof *f; k++)
    for (int i = 0; i < 4; i++) printf(" = %d\n", f[k](i));
  return 0;
}

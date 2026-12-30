/* object-settle-cond's calls */
int printf(const char *, ...);
int none(int), all(int), turns(int), again(int), pick(int), both(int), plain(int), first(int), deep(int), hint(int), told(int);
int note(int v) { printf(" n%d", v); return v; }
void out(int v) { printf(" %d", v); }
int main(void) {
  int (*const f[])(int) = { none, all, turns, again, pick, both, plain, first, deep, hint, told };
  for (unsigned k = 0; k < sizeof f / sizeof *f; k++)
    for (int i = 0; i < 2; i++) printf(" = %d\n", f[k](i));
  return 0;
}

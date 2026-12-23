/* R1: a call through an alias, musl's weak_alias(getc_unlocked, fgetc_unlocked) and a unit's alias attribute. */
int printf(const char *, ...);
void *fopen(const char *, const char *);
unsigned getc_unlocked(void *);
unsigned fgetc_unlocked(void *);
unsigned get(int);
int sign(unsigned);
int main(void) {
  void *f = fopen("/dev/null", "r");
  printf("%d %d\n", getc_unlocked(f) == 4294967295u, fgetc_unlocked(f) == 4294967295u);
  printf("%d %d\n", get(1) == 4294967295u, sign(4294967295u));
  return 0;
}

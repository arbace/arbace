/* object-retaddr-packed-refused.c's harness: the refused level's call too, for the mutant that prints it; written in assembly, so that the address after it
   has a name. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct __attribute__((packed)) step { short a, b; };
struct __attribute__((packed, aligned(16))) shelf { long a; };
void *plain(struct step);
__asm__(".text\n.globl at_level\nat_level: sub $8, %rsp\n call level\n.globl level_at\nlevel_at: add $8, %rsp\n ret\n");
extern char level_at;
void *at_level(struct shelf, int);
int main(void) {
  printf("%d\n", plain((struct step){ 0, 1 }) == 0);
  printf("%d\n", at_level((struct shelf){ 8 }, 9) == (void *)&level_at);
  return 0;
}

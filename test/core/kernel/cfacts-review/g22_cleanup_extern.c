#include <stdlib.h>
#include <unistd.h>
static int g = 1;
extern void ext_undo(int *);
static int f(const int *p) { int s = *p; { int z __attribute__((cleanup(ext_undo))) = 1; } return s * 10 + *p; }
static int f2(int *p) { *p = 1; { int z __attribute__((cleanup(ext_undo))) = 1; } return *p; }
void set_g(void) { g = 9; }
__asm__(".globl ext_undo\next_undo: jmp *hook(%rip)\n");
static void hk(int *z) { g = 9; }
void (*hook)(int *) = hk;
int main(void) { int r = f(&g); return r != 19 || f2(&g) != 9; }

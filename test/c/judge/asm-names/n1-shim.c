/* K3-S6's C shim (arbace.kernel.c2r's shim-text): printed by repr/c */
#include <stdio.h>
static int
g(int v)
{
    __asm__ goto ("jmp %l[y]" : : "r" (v), "r" (gobj) : : y);
    return 0;
y:
    return 1;
}

int
c2r_asm_8a11e0a6_g(int v)
{
    return g(v);
}

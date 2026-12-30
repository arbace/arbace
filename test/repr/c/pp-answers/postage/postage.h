#define FEE 45
struct step { int up_to, cents; };
#include_next <postage.h>
#define STEPS (int)(sizeof step / sizeof *step)

/* A switch on a constant with a case of 2^63 or more, `case -1` of an unsigned long (doc/core/SPEC.md §15.84): the cases are numbers of any size while the arms that cannot
   run are left out. Arbace's own, EPL-1.0. */
/* c2r-mutant: settle-long */
typedef unsigned long u64;
int low(int y) { switch (1ul) { case 1 ... 3: return y; case -1: return y + 3; } return 9; }
int last(int y) { switch (3ul) { case 1 ... 3: return y; case 0x8000000000000000ul: return y + 3; } return 9; }
int none(int y) { switch (4ul) { case 1 ... 3: return y; case -8 ... -1: return y + 3; default: y *= 2; } return y; }
int widest(int y) { switch (5ul) { case 4 ... 0xfffffffffffffffful: return y + 1; case 0: return y + 3; } return 9; }
int below(int y) { switch (-2l) { case -3 ... -1: return y + 4; case 0x7fffffffffffffffl: return y; } return 9; }
int narrow(int y) { switch ((unsigned char)1) { case 1: return y; case -1: return y + 3; } return 9; }
int brim(int y) { switch (5ul) { case 4 ... -1: return y + 5; default: y *= 2; } return y; }

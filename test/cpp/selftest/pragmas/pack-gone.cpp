#include "pack-chars.h"
#pragma pack(pop)
struct M { char c; int i; };
int main() { M m = {1, 2}; H h = {1, {2}}; return m.i + h.c; }

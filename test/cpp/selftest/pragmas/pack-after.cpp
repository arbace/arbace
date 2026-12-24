#include "pack-chars.h"
struct M { char c; int i; };
int main() { M m = {1, 2}; return m.i; }

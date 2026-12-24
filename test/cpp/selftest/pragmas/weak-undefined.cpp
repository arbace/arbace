#include "weak.h"
extern "C" int hook(void) { return 1; }
extern "C" int nosuch(void);
int main() { return nosuch ? nosuch() : hook(); }

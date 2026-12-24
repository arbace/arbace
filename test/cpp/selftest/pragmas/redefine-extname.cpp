#include "names.h"
extern "C" int getppid(void);
int main() { return getppid(); }

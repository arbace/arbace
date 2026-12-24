// error-attr's control: GNU's warning attribute, a diagnostic alone; the call is made
#include <stdio.h>
extern "C" int g() __attribute__((warning("g is deprecated here")));
extern "C" int g() { return 7; }
int main() { printf("%d\n", g()); return 0; }

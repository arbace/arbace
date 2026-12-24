/* ci-run verdict: exit 0. c-aot-steps-1224: musl's opendir asks open () < 0; the program's own open returns an unsigned -1. opendir reads it
   as the int it declares (the x86-64 ABI's eax). cf2g's prebuilt opendir kept the unsigned value and took the directory for opened. */
#include <dirent.h>
unsigned open (const char *p, int f, ...) { return -1u; }
int main (void) { return opendir ("/") != 0; }

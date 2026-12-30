/* kernel-1226: -fmacro-prefix-map=OLD=NEW: the last map given whose OLD begins the file's name.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
int main (void) { const char *f = strrchr (__FILE__, '/'); puts (f ? f + 1 : __FILE__); puts (strcmp (__FILE__, __BASE_FILE__) ? "two" : "one"); return 0; }

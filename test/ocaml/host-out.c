/* bin/oi host-out: a C program's end under oi cmain. What it printed is still in stdio's buffer, its standard output no terminal
   (its first line is not: musl writes that one at once, and learns there that it is no terminal): returning from main and exit(3) run the atexit function and write it, _Exit(4) does neither */
#include <stdio.h>
#include <stdlib.h>

static void last(void) { printf("last\n"); }

int main(int argc, char **argv) {
  atexit(last);
  printf("first\n");
  printf("%s\n", argv[argc - 1]);
  if (argv[1][0] == 'e') exit(3);
  if (argv[1][0] == 'n') _Exit(4);
  return 2;
}

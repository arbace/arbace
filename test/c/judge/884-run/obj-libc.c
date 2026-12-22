#include <errno.h>
#include <stdio.h>
#include <unistd.h>
extern char **environ;
int main (void) { errno = 0; return errno + (environ == 0) + (stdin == 0) + (stdout == 0) + (optind != 1); }

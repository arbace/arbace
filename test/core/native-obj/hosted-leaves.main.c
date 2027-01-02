/* Our own writing: the caller of hosted-leaves.c, and the way back it takes (hosted-mark.h). */
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "hosted-mark.h"
int parted(int, int, int); long back(long, long, long);
long jump[25];
int waits(int pid) { int st; waitpid(pid, &st, 0); return WEXITSTATUS(st); }
int main(void) { printf("%d %d\n", parted(1, 2, 3), parted(9, 8, 7)); printf("%ld %ld\n", back(1, 2, 3), back(9, 8, 7)); printf("%d\n", jump[8] != 0); return 0; }

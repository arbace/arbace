#include <stdio.h>
int common = 500, programs = 6, seen = 300; int asked(void) { return 11; } int of_program(int k) { return k * 2; }
extern int shows(int);
int main(void) { for (int n = 0; n < 2; n++) for (int k = 0; k < 6; k++) printf("%d ", shows(k)); printf("%d %d %d\n", common, programs, seen); return 0; }

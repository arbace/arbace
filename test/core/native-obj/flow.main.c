/* Our own writing. */
#include <stdio.h>
struct s { int f; }; int flows(struct s *), loops(int), joins(int), again(int), levels(int), stale(int, int), into(int), parts(int *, int *), itself(int); extern int count;
int main(void) { struct s a = { 0 }, b = { 3 }; printf("%d ", flows(&a)); printf("%d ", flows(&b)); printf("%d ", loops(0)); printf("%d ", loops(1)); printf("%d\n", loops(3)); printf("%d ", joins(2)); printf("%d ", joins(3)); printf("%d %d %d\n", again(0), again(1), levels(4)); printf("%d ", stale(1, 0)); printf("%d ", stale(1, 1)); printf("%d ", stale(0, 0)); printf("%d ", into(4)); int u = 1; printf("%d\n", parts(&u, &count)); printf("%d %d\n", itself(-4), itself(0)); return 0; }

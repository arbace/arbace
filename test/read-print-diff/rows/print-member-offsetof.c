#include <stddef.h>
struct s { int pad; union { int h; } u; };
#define h u.h
int main(void) { return (int)(offsetof(struct s, h) + __builtin_offsetof(struct s, h)) - 8; }

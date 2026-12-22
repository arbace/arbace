#include <stddef.h>
#define N nullptr
int main(void) { return _Generic(N, nullptr_t: 0, void *: 1, default: 2); }

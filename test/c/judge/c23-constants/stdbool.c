#include <stdbool.h>
#include <stddef.h>
int main(void) { return _Generic(true, bool: 0, default: 1); }

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
double half(double x) { return x / 2; }
static char buf[64];
const char *greet(const char *who) { snprintf(buf, sizeof buf, "hello %s", who); return buf; }
signed char small(signed char c) { return c; }
bool is_big(int n) { printf("(is_big %d)\n", n); return n > 100; }
const char *none(void) { return 0; }

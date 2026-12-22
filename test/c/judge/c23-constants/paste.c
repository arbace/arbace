#define C(a, b) a ## b
int main(void) { int truex = 1; return (C(tr, ue) != 1) + _Generic(C(fal, se), bool: 0, default: 1) + _Generic(C(null, ptr), void *: 1, default: 0) + C(true, x) - 1; }

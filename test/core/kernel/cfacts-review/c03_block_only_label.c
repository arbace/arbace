int m(int *p) { return *p; }
static int s(int *p) { return *p; }
int main(void) { int x = 1; extern __typeof__(m) mm __asm__("m"); return mm(&x) + m(&x) + s(&x) - 3; }

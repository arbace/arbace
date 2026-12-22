#define true(x) (x + 1)
int main(void) { return true(1) - 2 + !true; }

int main(void) { int x = 1; switch (x) { case 1: if (x) __attribute__((fallthrough)); default: x = 0; } return x; }

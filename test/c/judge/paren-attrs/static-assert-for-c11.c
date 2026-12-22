int main(void) { int m = 0; for (_Static_assert(1, "x"); m < 2; m++) { } return m - 2; }

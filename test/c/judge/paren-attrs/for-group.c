int main(void) { for (struct { int a; } s = {0}, *t = &s; t->a;) { } return 0; }

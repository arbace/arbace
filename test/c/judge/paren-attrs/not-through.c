/* queue 873: an attribute of a declaration (alias) before a pointer's `*` is not the pointer's: gcc ignores it with a warning */
int x = 5;
int (__attribute__((alias("x"))) *p) = &x;
int main(void) { return *p - 5; }

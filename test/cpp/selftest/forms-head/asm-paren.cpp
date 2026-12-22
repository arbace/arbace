// std: gnu++20
// queue 872: an asm label after a declarator in parentheses
int t(int x) { return x; }
int u(int x) { return 1; }
int (*real)(int) asm("the_label") = t;
extern int (*alias)(int) asm("the_label");
int (*other)(int) = u;
int main() { return alias(0); }

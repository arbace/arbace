// std: gnu++20
// queue 872: a function declared through a typedef, an attribute after its name
typedef int F(int);
int f(double) { return 1; }
F f [[gnu::cold]];
int main() { return f(0); }
int f(int) { return 0; }

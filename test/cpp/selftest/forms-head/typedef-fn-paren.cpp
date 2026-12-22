// std: gnu++20
// queue 872: a function declared through a typedef, its name in parentheses: an overload
// text: {:type 1}
typedef int F(int);
int f(double) { return 1; }
F (f);
int main() { return f(0); }
int f(int) { return 0; }

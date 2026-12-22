// after-tag 255: the parentheses round a literal initializer or a literal default argument are kept (`int a = (0);` printed
// `int a = 0;`, and a function with `int x = (3)` was its text)
int a = (0);
int b = ((1));
int c ((2));
static int f(int x = (3)) { return x; }
int main() { int d = (4); int e = (a); return a + b + c + d + e - 7 + f() - 3; }

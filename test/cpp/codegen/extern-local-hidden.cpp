extern "C" int printf(const char *, ...);
// a block-scope extern declaration under a local of the same name in an outer block names the namespace's variable: g++ 15.2
// prints 9 4
int z = 3;
int f() { int z = 9; { extern int z; z += 1; } return z; }
int main() { int a = f(); printf("%d %d\n", a, z); }

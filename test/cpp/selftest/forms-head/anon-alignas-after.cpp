// std: gnu++20
// queue 872: alignas after an unnamed union's key
struct S { char c; union alignas(16) { int a; }; };
int main() { return alignof(S) - 16; }

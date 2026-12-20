// std: gnu++20
// queue 872: alignas before an unnamed union: text
// text: {:unaccounted 1}
struct S { alignas(16) union { int a; }; char c; };
int main() { return alignof(S) - 16; }

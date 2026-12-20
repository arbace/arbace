// std: gnu++20 (clang only: g++ refuses the original, whose designator is a range)
// text: {:designator 1}
int a[4] = {[0 ... 3] = 7};
int main() { return a[3] == 7 ? 0 : 1; }

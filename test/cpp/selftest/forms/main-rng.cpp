// std: gnu++20
// text: 1
int a[4] = {[0 ... 3] = 7};
int main() { return a[3] == 7 ? 0 : 1; }

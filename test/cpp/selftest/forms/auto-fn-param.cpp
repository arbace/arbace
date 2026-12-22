// std: gnu++20
int fa(auto fp()) { return fp(); }
int one() { return 1; }
int main() { return fa(one) - 1; }

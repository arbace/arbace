// cpp-small-1224: a list longer than its array; it had been written past the end
int main() { int a[2] = {1, 2, 3}; return a[0]; }

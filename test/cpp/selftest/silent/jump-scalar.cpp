// cpp-goto-1224: past an initialized scalar
int main() { goto L; int x = 5; L: return x; }

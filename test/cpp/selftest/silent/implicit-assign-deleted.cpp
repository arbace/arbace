// cpp-small-1224: V's implicit operator= calls a deleted one
struct N { N() {} N &operator=(const N &) = delete; }; struct V { N n; };
int main() { V a, b; b = a; }

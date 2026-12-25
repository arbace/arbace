#define L(X) X(1) X(2)
int a[] = {
#define X(n) n,
    L(X)
#undef X
    3
};
int main(void) { return a[2] - 3; }

#define L(X) X(A) X(B)
enum e {
#define X(n) n,
    L(X)
#undef X
    C
};
int main(void) { return C - 2; }

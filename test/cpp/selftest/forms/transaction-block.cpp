// std: gnu++17
// after-tag 241: GNU's transactional memory block (g++ -fgnu-tm; clang has none), which the parser declines, is kept whole as its
// text: before, the text ended at the first ; inside and the block's } closed the function, the print unbalanced
// declines: 2
// text: {:NativeDecline 2}
int n;
int g(int x) { __transaction_atomic { n += x; } return n; }
int h(int x) { if (x) __transaction_relaxed { n -= x; n += x; } return n; }
int main() { return g(0) + h(0); }

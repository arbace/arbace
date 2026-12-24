// the calling convention of three signatures (compare `clang++ -std=c++23 -O0 -S -emit-llvm`'s define lines)
struct L { long double x; };
struct H { alignas(16) int x; };
L retl() { return L{1.5L}; }
H reth() { return H{3}; }
int take(long double a, long double b, long double c, long double d, long double e, long double f, H h) { return h.x; }
int main() { return (int)retl().x + reth().x + take(1, 2, 3, 4, 5, 6, H{4}) - 8; }

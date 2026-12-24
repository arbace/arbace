// cpp-cond-temporary-1224: in constant evaluation; clang++ 23's output, g++ 15.2 crashes
extern "C" int printf(const char*,...);
struct C{int v;constexpr C(int k):v(k){}constexpr~C(){v=0;}};constexpr int ce(bool b){C c(1);const C&k=b?static_cast<const C&>(C(2)):c;const C&j=b?c:static_cast<const C&>(C(3));return k.v*10+j.v;}
int main(){printf("%d %d\n",ce(true),ce(false));static_assert(ce(true)==21&&ce(false)==13);}

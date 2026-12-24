// a32a's review of cpp-friends-1224 at 206aeb9495, its b/c3 (cpp-friends-review-1224.md); at C++23 clang 7 ; gxx 7 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct A { typedef int V; private: int p = 7; template<class T> friend auto get(T t, V) -> decltype(t.p); }; template<class T> auto get(T t, int) -> decltype(t.p) { return t.p; } template<class T> int get(T, ...) { return -1; } int main() { out(get(A(), 1)); }

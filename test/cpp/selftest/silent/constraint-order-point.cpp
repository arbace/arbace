// [temp.constr.order] asked from a template before the function templates and their concepts (cpp-tuple-point-1225; ambiguous before).
extern "C" int printf(const char *, ...);
template <class T> struct ms { static constexpr int c = ac(T()); };
template <class T> struct ns { static constexpr int c = ad(T()); };
template <class T> struct os { static constexpr int c = ae(T()); };
template <class T> concept l1 = true;
template <class T> concept lc = l1<T> && sizeof(T) == 4;
template <class T> struct G { };
template <class T> constexpr int ac(G<T>) { return 1; } template <lc T> constexpr int ac(G<T>) { return 2; }
template <l1 T> constexpr int ad(G<T>) { return 1; } template <lc T> constexpr int ad(G<T>) { return 2; }
template <class T> requires l1<T> constexpr int ae(G<T>) { return 1; } template <class T> constexpr int ae(G<T>) requires lc<T> { return 2; }
int main() { printf("%d %d %d\n", ms<G<int>>::c, ns<G<int>>::c, os<G<int>>::c); }

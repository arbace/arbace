// cx2-assert-1225: what needs Never<int> is a definition nothing needs: a member function nothing calls, a default member initializer and a subobject of a class only named
template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct W { int g() { return Never<T>::v; } int h() { return 1; } }; W<int> w;
template <class T> struct N { int i = Never<T>::v; }; N<int> *n; template <class T> struct Out { Never<T> n; int v; }; Out<int> *op;
int main() { return w.h() - 1 + (op != nullptr) + (n != nullptr); }

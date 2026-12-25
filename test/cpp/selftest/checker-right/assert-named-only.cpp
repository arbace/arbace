// cx2-assert-1225: a class template's specialization that is only named is not instantiated ([temp.inst]/2), nor its false static_assert judged
template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct Never<T *> { static_assert(sizeof(T) == 98); }; template <class T> struct Mc { struct I { static_assert(sizeof(T) == 99); }; I *p; }; template <class T> int s(T *) { return 1; }
template <bool B> struct Sel { static_assert(B); }; template <class T> using Al = Sel<sizeof(T) == 4>;
Never<int> *np; Never<char> &(*fp)(Never<long>); extern Never<int> en; Never<int> *a[3]; Never<int> (*b)[3]; Never<int *> *x; Al<char> *ap; Al<int> ai; Mc<int> mc; Never<int> f(Never<int>); void g(Never<char> *) {} Never<char> *ap2;
int main() { extern Never<int> le; Never<int> *l = np; void *v = nullptr; auto p = static_cast<Never<int> *>(v); g(nullptr); (void)l; (void)::s(np); (void)(s)(np); (void)(np == l); void g(Never<char> *); g(ap2); return p ? 1 : 0; }

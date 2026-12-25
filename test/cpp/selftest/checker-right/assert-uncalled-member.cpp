// cpp-adl-off-1225: a class template's member functions and a function template's specialization that nothing calls: their results, parameters and locals need nothing
template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct S { Never<T> *n; Never<T> body() { throw 1; } void par(Never<T>) {} void loc() { Never<T> l; } int ok() { return 1; } }; template <class T> Never<T> *name(Never<T> *p) { return p; }
int main() { S<int> s; (void)s; return s.ok() - 1; }

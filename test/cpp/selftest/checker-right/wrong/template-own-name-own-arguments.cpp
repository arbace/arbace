template <class T> struct te;
template <class T> struct te<T *> { using type = typename te<T *>::nope; };
int main() { }
// error: 'nope' in 'te' does not name a type

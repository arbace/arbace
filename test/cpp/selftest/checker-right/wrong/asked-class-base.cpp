template <class T> struct X : T { }; template <class T> concept C = requires { sizeof(X<T>); };
int main() { return C<int>; }
// error: base type

// std: gnu++20
// after-tag 245 (855's second look): a declaration kept as its text whose template header holds an #if line and whose #endif follows it:
// the text is cut, without the conditional's lines (before 872's e7663de48 the text kept the #if and the print lost the #endif)
// text: {:ConceptDecl 1, :template 1, :conditional-cut 3}
template <class T> concept C = sizeof(T) > 1;
template <class T> requires C<T> struct R { enum E : int; };
template <class T> requires C<T>
#if 1
struct W { int w; };
#endif
template <class T> requires C<T>
#if 1
int w(T) { return 1; }
#endif
template <class T> requires C<T>
#if 1
enum R<T>::E : int { e = 1 };
#endif
int main() { return W<int>{0}.w + w(1) + R<int>::e - 2; }

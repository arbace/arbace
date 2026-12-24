struct Tag {}; template <class T, class G = Tag> struct D { int f(); }; template <class T> struct D<T, Tag> { int f(); }; template <class T> int D<T>::f() { return 3; } template <class T, class G> int D<T, G>::f() { return 1; }
int main() { }

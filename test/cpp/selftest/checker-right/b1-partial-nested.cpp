struct Tag {}; template <class T, class G = Tag> struct D { int f(); }; template <class T> struct D<T, Tag> { struct I { int h(); }; }; template <class T> int D<T>::I::h() { return 4; }
int main() { }

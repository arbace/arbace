template <class T> struct It {}; struct S { friend char g(It<S>); }; int main() { return sizeof(g(It<int>{})); } // error: g

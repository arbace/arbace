template <class T> struct Box { T a[3]; int n; }; struct X { int v; int Box<X>::*mp; }; int main() { return 0; } // error: incomplete

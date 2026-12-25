template <class T> struct Box { T a[3]; virtual void p() = 0; }; struct X { int v; int m(Box<X> b) { return 0; } }; int main() { return 0; } // error: abstract

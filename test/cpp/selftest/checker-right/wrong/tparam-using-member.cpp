template <class U> struct W { int T = 0; }; template <class T> struct A : W<T> { using W<T>::T; }; int main() { return A<int>().T; } // error: shadows template parameter

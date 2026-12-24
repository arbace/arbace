template <class T> struct HB { private: ~HB(); }; template <class T> struct H : HB<T> {};
int main() { H<int> h; return 0; } // error: call to deleted function

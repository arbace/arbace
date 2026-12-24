template <class U> struct Ho { }; template <class U> struct Ho<U *> { int k; ~Ho(); }; template <class U> Ho<U *>::~Ho() { k = 1; }
int main() { }

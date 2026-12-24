template <class U> struct Ho { void set(U); }; template <class U> struct Ho<U *> { U *p; void set(U x); }; template <class U> void Ho<U *>::set(U x) { *p = x; }
int main() { }

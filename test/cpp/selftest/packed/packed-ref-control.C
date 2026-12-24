// cpp-packed-ref-1224: the control, failing by design: a const reference to a packed field binds a temporary of its value, which
// g++ 15.2 takes (ptemp.cpp's run), and so does ours; marked here as if refused
struct __attribute__((packed)) S { char c; int i; };
void f(S &s) { const int &r = s.i; (void)r; }  // { dg-error "cannot bind packed field" }

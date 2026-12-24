class Q { int v = 4; friend auto h(const Q &o) -> decltype(o.v); }; auto k(const Q &o) -> decltype(o.v) { return 1; } int main() { return k(Q()); } // error: private member

// cpp-part-address-1225: a constexpr object that holds the address of a thread's object, [expr.const]/13; it had been taken
struct H { int *p; };
thread_local int t;
constexpr H h{&t};
int main() { return h.p != &t; }

// cpp-null-const-1224: a linkage specification stands at namespace scope alone ([dcl.link]); in a function g++ 15.2 and
// clang++ 23 refuse it (the queue's 44ea9996da, extern-local-c), and the checker had taken it without a word
extern "C" { int cz = 4; }
int f() { extern "C" int cz; return cz; }  // { dg-error "expected unqualified-id before string constant" }
int main() { return f(); }

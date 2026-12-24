struct S { int v; }; int main() { S s{0}, t{1}; bool b = true; S &&x = b ? static_cast<S &&>(s) : static_cast<S &&>(t); return x.v; }

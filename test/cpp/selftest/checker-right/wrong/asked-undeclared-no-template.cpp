// cpp-concepts-back-1225: outside a template a name found nowhere in a requires-expression is an error ([expr.prim.req.general]/5)
struct S {}; template <class T> concept F = requires(T t) { foo(t); }; int main() { return requires(S s) { foo(s); } || F<S>; }
// error: undeclared identifier

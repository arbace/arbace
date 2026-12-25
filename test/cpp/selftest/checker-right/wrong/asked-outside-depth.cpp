// cpp-concepts-back-1225: an error outside the immediate context of a question is the program's, no answer "no" ([temp.deduct.general]/8-9): an instantiation without end
namespace n { template <int N, class T> concept Foo = requires(T t) { foo<N + 1>(t); }; struct S {}; template <int N, class T> requires Foo<N, T> int foo(T t) { return foo<N + 1>(t); } } int main() { return foo<1>(n::S{}); }
// error: template instantiation depth

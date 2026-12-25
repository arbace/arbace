// cpp-concepts-back-1225: an error outside the immediate context of a question is the program's, no answer "no" ([temp.deduct.general]/8-9): a concept whose satisfaction asks for itself
namespace n { template <class T> concept Fooable = requires(T t) { foo(t); }; template <Fooable T> int foo(T) { return 1; } struct S {}; } template <class T> concept Asks = requires(T t) { foo(t); }; int main() { return Asks<n::S>; }
// error: depends on itself

// cpp-concepts-back-1225: an error outside the immediate context of a question is the program's, no answer "no" ([temp.deduct.general]/8-9): a lambda's body
template <class T> concept HasValue = requires { [] { T::value; }; }; template <HasValue T> int f() { return 1; } template <class T> int f() { return 2; } int main() { return f<int>(); }
// error: is not a class

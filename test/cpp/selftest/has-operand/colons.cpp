// review 495's F1 and question 1: in C++ the scope is the one token `::` (libcpp lexes it so); `: :` is no scope, and
// c_common_has_attribute takes two `:` for one only in C (c-lex.cc:358, `!c_dialect_cxx ()`): gcc's "missing ')'" and 0
int a = __has_cpp_attribute(gnu: :noreturn);
int b = __has_cpp_attribute(gnu :: noreturn);
int c = __has_builtin(gnu::__builtin_abs);

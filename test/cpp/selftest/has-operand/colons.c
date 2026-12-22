// review 495's F1 in C's configuration (repr/c's preprocessor is C's too): below C23 `::` is two `:` tokens, a scope when the
// second follows the first at once (libcpp's COLON_SCOPE, gcc-15.2.0's libcpp/lex.cc `case ':'`, gcc/c-family/c-lex.cc:358-376);
// `: :` is no scope there either; the names joined, `un used` was asked as `unused`
int a = __has_attribute(gnu::noreturn);
int b = __has_attribute(gnu :: noreturn);
int c = __has_attribute(gnu: :noreturn);
int d = __has_attribute(un used);
int e = __has_c_attribute(gnu::);

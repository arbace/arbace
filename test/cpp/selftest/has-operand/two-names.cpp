// review 495's F1: an operand of two names, written or from a macro, is gcc's error "missing ')' after" (gcc-15.2.0's
// gcc/c-family/c-lex.cc, c_common_has_attribute and c_common_lex_availability_macro; clang's too), answered 0 with no lookup; the
// reader once read the joined text `nodiscard`, `__builtin_abs`, `noinline` (201907, 1, 1, no error)
int a = __has_cpp_attribute(nodis card);
int b = __has_builtin(__builtin_ abs);
int c = __has_attribute(no inline);
#define N nodis card
int d = __has_cpp_attribute(N);
#define F cxx_rtti && 1
#if __has_feature(F)
int r;
#endif
int z;

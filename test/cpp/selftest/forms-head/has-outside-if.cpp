// std: gnu++23
// after-tag 222: __has_builtin, __has_attribute and __has_cpp_attribute outside a directive are answered as g++ answers them (GCC
// 15.2's libcpp/macro.cc and c-family/c-lex.cc: no error there, only __has_include and __has_embed refuse), where the shared
// preprocessor threw "dequeue.peek {}" (its main stream had no peek); the forms and the print hold the answers
static_assert(__has_builtin(__builtin_bit_cast), "");
static_assert(__has_cpp_attribute(nodiscard) >= 201603, "");
static_assert(__has_attribute(noinline), "");
#define HAS(x) __has_builtin(x)
static_assert(HAS(__builtin_bit_cast) && HAS(__add_pointer), "");
int main() { return __has_builtin(__builtin_bit_cast) - 1; }

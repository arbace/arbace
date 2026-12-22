// after-tag 444: the operator, its parenthesis and its operand over several lines outside a directive (libcpp reads no new-line there)
int a = __has_attribute
(unused);
int b = __has_cpp_attribute (
  gnu::noreturn
);
int c = __has_builtin (

__add_pointer

);

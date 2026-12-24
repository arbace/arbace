// cpp-alignas-1224: an undeclared name in sizeof's operand; a file of its own, for after such an error the checker holds back what it says of a
// class's own alignment.
// std: gnu++23
struct E { alignas(sizeof y) int b; }; // { dg-error "" }

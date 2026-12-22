// std: gnu++17
// after-tag 249: the _Pragma operator, written or from a macro invoked between the items, is ^:c/operator (c/pragma TEXT) where it
// stands, printed as the operator; pack's changes the sizes main checks
#define PACK _Pragma("pack(push, 1)")
#define POP _Pragma("pack(pop)")
_Pragma("pack(push, 1)")
struct A { char c; int i; };
_Pragma("pack(pop)")
PACK
struct B { char c; int i; };
POP
struct C { _Pragma("pack(push, 2)") struct D { char c; int i; } d; _Pragma("pack(pop)") char e; };
_Pragma("message(\"a \\\\ quote\")")
int main() {
  _Pragma("GCC diagnostic push")
  int r = sizeof(A) + sizeof(B);
  _Pragma("GCC diagnostic pop")
  return r - 10 + (sizeof(C) - 8);
}

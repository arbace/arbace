/* A push_macro or pop_macro operator is seen by the rest of its own line: ci executed it after the line, so a use beside it read the
   macro as it was before, in silence (the review of c-left-3-1223, prag1.c). In the text, from an object macro's body, and in a
   macro's argument, where the argument is expanded first and the pragma met after it. gcc 15.2.0, -O0 and -O2: 0. */
#define X 1
#define X1 100
_Pragma("push_macro(\"X\")")
#undef X
#define X 2
#define POPX _Pragma("pop_macro(\"X\")") X
#define PUSH _Pragma("push_macro(\"X\")")
#define ID(a) a
#define CAT(a, b) a##b
#define WRAP(d) _Pragma("push_macro(\"X\")") d _Pragma("pop_macro(\"X\")")
int a = X;  _Pragma("pop_macro(\"X\")") int b = X; PUSH
#undef X
#define X 3
int c = X; int d = POPX; int e = X; PUSH int f = X;
#undef X
#define X 4
int g = ID(_Pragma("pop_macro(\"X\")") X); int h = X; PUSH int i = X; _Pragma("pop_macro(\"X\")") int j = X;
_Pragma("push_macro(\"X\")") _Pragma("push_macro(\"X\")")
#undef X
#define X 5
int k = X; _Pragma("pop_macro(\"X\")") _Pragma("pop_macro(\"X\")") int l = X;
PUSH
#undef X
#define X 6
int m = ID(ID(X) + ID(_Pragma("pop_macro(\"X\")") X)) + X; WRAP(int n = X;) int o = CAT(X, 1) + X;
int main(void) {
  if (a != 2 || b != 1 || c != 3 || d != 1 || e != 1 || f != 1) return 1;
  if (g != 4 || h != 1 || i != 1 || j != 1 || k != 5 || l != 1) return 2;
  return m != 13 || n != 1 || o != 101 ? 3 : 0;
}

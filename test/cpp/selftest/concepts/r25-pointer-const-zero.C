// cpp-requires-ptr-1224: a constant variable of value 0 is no null pointer constant since C++11 (CWG 903), an integer literal
// alone is; g++ 15.2's words in both modes at the lines of the queue's a0c0e399cf (f4-const-zero.C, namespace scope), clang 23
// refusing the same lines; the same in a function
// judged: all
constexpr int N = 0;
int *p;
bool x = p == N;   // { dg-error "ISO C\\+\\+ forbids comparison between pointer and integer" }
int *q = N;        // { dg-error "invalid conversion from 'int' to 'int\\*'" }
bool y = p == 0;
int *r = 0;
void f() {
  bool x2 = p == N;  // { dg-error "ISO C\\+\\+ forbids comparison between pointer and integer" }
  int *q2 = N;       // { dg-error "invalid conversion from 'int' to 'int\\*'" }
  (void)x2; (void)q2;
}
template <class T> concept EqN = requires (T a) { a == N; };
template <class T> concept Eq0 = requires (T a) { a == 0; };
static_assert(!EqN<int*>);
static_assert(Eq0<int*>);
int main() { return 0; }

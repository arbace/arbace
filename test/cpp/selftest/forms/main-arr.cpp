// std: gnu++20 (clang only: g++ refuses the original, whose designators are out of order)
// text: {:designator 1}
enum { A, B };
const char *names[] = {[B] = "b", [A] = "a"};
typedef void F(int);
int main() { return names[A][0] == 'a' ? 0 : 1; }

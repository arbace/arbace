// std: gnu++20
// text: 1
enum { A, B };
const char *names[] = {[B] = "b", [A] = "a"};
typedef void F(int);
int main() { return names[A][0] == 'a' ? 0 : 1; }

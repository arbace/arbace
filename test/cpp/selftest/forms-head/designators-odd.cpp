// std: gnu++20
// queue 872: designators beside comments, directives and raw strings
// text: {:designator 6, :overlap 1}
enum { A, B };
const char *n[] = {
#define TWO \
  [0] = 1
  [B] = "b", [A] = "a"
};
const char *m[] = { R"(
# not a directive {
)", [0] = "a" };
int k[] = {[(B)] = 1, [(A)] = 0};
int l[] = {[A] = 0, 5, [A + 2] = 0};
int j[] = {/* c */ [B] /* d */ = /* e */ 1, [A] = 0};
struct P { int x, y; } ps[] = {[B] = {.y = 1}, [A] = {.y = 0}};
int main() { return n[0][0] - 'a' + m[0][0] - 'a' + k[0] + l[0] + j[0] + ps[0].y; }

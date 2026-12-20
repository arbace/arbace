// std: gnu++20
// queue 872: designators a macro writes, with its value or alone: the text, once
// text: {:designator 14}
enum { A, B };
#define IDX(i, v) [i] = v
#define D(f, v) .f = v
#define XE .y = 1
#define LST {.y = 2}
#define OPEN {
const char *n[2] = {IDX(B, "b"), IDX(A, "a")};
struct P { int x, y; };
union U { int a; float b; };
P p = {D(y, 1)};
P q = {XE};
P q2{D(y, 5)};
P r = LST;
P s = OPEN .y = 3 };
U u = {D(b, 1.0f)};
int f(P p) { return p.y; }
int g(U u) { return u.b == 1.0f; }
#define TWO 1, 2
int two[] = {TWO};
int l(int n) { return n; }
int main() { P z[] = {{XE}, LST, {D(y, 4)}}; return n[0][0] - 'a' + p.y + q.y + r.y + s.y + q2.y + (u.b == 1.0f) + f({XE}) + f(LST) + f({D(y, 1)}) + f(P{XE}) + g({D(b, 1.0f)}) + z[1].y - 22 + (l(1) - 1) + (two[1] - 2); }

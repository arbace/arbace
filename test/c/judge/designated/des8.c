struct S { char s[4]; int b : 3, c : 4; int d; };
struct T { struct S s; int e; };
int main(void) { struct T t = {.s.s = "ab", 2, 5, 6, 7}; struct T u = {.s.s[1] = 1, 2, 3, 1, 5, 6, 7}; struct T v = {.s.b = 2, 5, 6, 7}; return !(t.s.s[1] == 'b' && t.s.b == 2 && t.s.c == 5 && t.s.d == 6 && t.e == 7) + !(u.s.s[1] == 1 && u.s.s[3] == 3 && u.s.b == 1 && u.s.c == 5 && u.s.d == 6 && u.e == 7) * 2 + !(v.s.b == 2 && v.s.c == 5 && v.s.d == 6 && v.e == 7) * 4; }

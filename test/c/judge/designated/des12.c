union U { int i[2]; char c; };
struct S { union U u; int z; };
int n;
static int g(void) { return ++n; }
int main(void) { struct S s = {.u.i[0] = 1, 2, 3}; struct S t = {.u.c = 4, 5}; struct S k = {.u = {.i = {g(), g()}}, .u.i[1] = 9, 6}; char h[2][3] = {[0] = "ab", "cd"}; char e[][3] = {[1] = "ab", "cd"}; char b[][3] = {[0][1] = 1, 2, 3}; return !(s.u.i[0] == 1 && s.u.i[1] == 2 && s.z == 3) + !(t.u.c == 4 && t.z == 5) * 2 + !(k.u.i[1] == 9 && k.z == 6) * 4 + !(h[1][1] == 'd') * 8 + !(sizeof e == 9 && e[2][0] == 'c') * 16 + !(sizeof b == 6 && b[1][0] == 3) * 32; }

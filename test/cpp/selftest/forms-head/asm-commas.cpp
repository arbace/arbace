// std: gnu++20
// queue 872: asm labels after commas, comments and directives
// text: {:TemplateArgument 1}
template <class T, int N> int v = 1;
template <> int v<int, 3> asm("v_i3") = 0;
struct C {};
C operator,(C a, C) asm("comma");
C operator,(C a, C) { return a; }
template <class T, int N> int f() { return 1; }
template <> int f<int, 3>() asm("f_i3");
template <> int f<int, 3>() { return 0; }
int x /* ; */ asm("xx") = 0;
int y // , {
 asm("yy") = 0;
int z
#if 1
 asm("zz")
#endif
 = 0;
int main() { return v<int, 3> + f<int, 3>() + x + y + z; }

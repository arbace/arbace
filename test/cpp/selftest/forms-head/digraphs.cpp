// std: gnu++20
// queue 872: lists and designators in digraphs
// text: {:designator 2}
struct P { int x, y; };
enum { A, B };
int main() { int a<:2:> = <%<:B:> = 0, <:A:> = 7%>; const char *q<::> = <%<:B:> = "b", <:A:> = "a"%>; P p = <%.y = 0%>; P r = <%.x = 1, .y = 0%>; return a[1] + p.y + r.y + (q[0][0] - 'a'); }

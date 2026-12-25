struct in { int x; };
struct s { struct in a; } g;
#define x a.x
int main(void) { struct s *p = &g; p->x = 3; return p->x - 3; }

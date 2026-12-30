/* keep: typedef int num */
typedef int num;
struct s { int num; };
int f(struct s *p) { return p->num + (int)sizeof(num); }

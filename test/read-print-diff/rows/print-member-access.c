struct s { union { int h; } u; };
#define h u.h
struct s v;
int main(void) { v.h = 1; return v.h - 1; }

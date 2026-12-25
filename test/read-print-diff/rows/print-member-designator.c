struct s { union { int h; } u; };
#define h u.h
struct s v = { .h = 1 };
int main(void) { return (struct s){ .h = 2 }.u.h - 2; }

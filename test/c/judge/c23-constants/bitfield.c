struct s { unsigned a : true; };
#define T true
int a[T + 1];
int main(void) { struct s s = {T}; return s.a - 1 + sizeof a - 8; }

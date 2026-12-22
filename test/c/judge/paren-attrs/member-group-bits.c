struct s { enum { E } x : 3, y : 4; };
int main(void) { struct s s = {0}; return s.x + s.y; }

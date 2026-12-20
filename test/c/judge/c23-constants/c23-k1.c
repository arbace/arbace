#define P _Generic(true, bool: 1, int: 2)
#define Q _Generic(nullptr, void *: 1, default: 2)
#define W(x) typeof(x) v = x; int w = 0
int main(void) { W(true); return (P == 1 ? 0 : 1) + (Q == 2 ? 0 : 2) + (sizeof(v) == 1 ? 0 : 4) + w; }

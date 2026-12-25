struct in6 {
    union {
        unsigned char a8[16];
        unsigned int a32[4];
#define a8 u.a8
    } u;
#define a32 u.a32
    int scope;
};
struct t {
    struct { int y; } b;
#define y b.y
};
int main(void)
{
    struct in6 a = { 0 };
    struct t v = { 0 };
    return a.a8[1] + a.a32[2] + v.y;
}

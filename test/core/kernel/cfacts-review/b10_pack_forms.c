#pragma pack(push, 1)
struct a { char c; int i[2]; };
#pragma pack(pop)
typedef int un __attribute__((aligned(1)));
struct b { char c; un i; long l; };
struct __attribute__((packed, aligned(8))) d { char c; int i; };
struct __attribute__((packed)) in { char c; int i; long l; };
struct e { long l; struct in x; };
static int f(const int *p) { return p[1]; }
static int g(const int *p) { return *p; }
static int h(const int *p) { return *p; }
static int k(const int *p) { return *p; }
int main(void) { struct a x = {1, {2, 3}}; struct b y = {1, 4, 5}; struct d z = {1, 6}; struct e w = {1, {2, 7, 8}}; return f(x.i) + g(&y.i) + h(&z.i) + k(&w.x.i) != 20; }

// std: gnu++20
// queue 872: a class or an enumeration first named or defined in a typedef or a pointer's declaration is a form, the two one group
typedef struct Later First;
typedef struct Later Second, *Third;
typedef struct { int a; } B;
typedef struct { int a; } B2, *PB2;
typedef enum { x, y } E;
typedef enum EE { z = 3 } E2;
typedef struct S3 { int a; } S3, *PS3;
typedef const struct { int a; } C4;
struct Other *other;
struct W
{
    typedef struct { int a; } B;
    typedef struct Inner *I;
    struct Deep *deep;
};
struct Later { int v; };
int main()
{
    typedef struct { int a; } L;
    typedef int J, *K;
    struct Local *local = nullptr;
    L l = {1};
    J j = 1;
    K k = &j;
    First f = {2};
    Third t = &f;
    B2 b2 = {3};
    PB2 pb = &b2;
    C4 c = {4};
    W w = {nullptr};
    return l.a + *k + t->v + pb->a + c.a + y + z == 15 && !other && !local && !w.deep ? 0 : 1;
}

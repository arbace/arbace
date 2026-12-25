struct s {
    int k;
    union {
        int u;
        float f;
    } un;
    struct {
        int a;
    };
};

struct s v;

int
main(void)
{
    return v.un.u + v.a;
}

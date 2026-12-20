// std: gnu++20
// queue 872: a declaration kept as text with one half of a conditional in it: the conditional lines and the group not taken go, a #define in the
// group taken stays
// text: {:conditional-cut 2}
#define END
int a[2] = {[0] = 1
#if 1
#define V 2
    , [1] = V} END;
#else
    , [1] = 5};
#endif
#if 1
int b[2] = {[0] = 0
#endif
    , [1] = V};
int main() { return a[0] - 1 + a[1] - 2 + b[0] + b[1] - V; }

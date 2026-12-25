struct t { union { int y; } b; int y; };
int k =
#define y b.y
0;
#define F(v) v.y
int f(struct t v) { return F(v); }
struct u { struct { int q; } c; int z;
#define z zz
};
#define zz c.q
#define W(v) v.z
#define G(v) W(v)
int main(void) { struct u v = { 0 }; return G(v); }

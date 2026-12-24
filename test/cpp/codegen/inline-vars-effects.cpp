// cpp-inline-vars-1224: unused inline scalars and references: one whose initializer has an effect (an assignment, a call, an increment, a new, a conversion
// function) runs; one of operators alone stays out, folded or not (quiet*, not in the forms). g++'s and clang++'s output.
extern "C" int printf(const char *, ...); inline int say(int x) { printf("say %d\n", x); return x; }
inline int n1 = 3; inline int quiet1 = n1 + 1; inline const char *quiet2 = (const char *)0 + 1; inline int &quiet3 = n1; inline bool quiet4 = &n1 == &quiet1; inline int cc = 0;
inline int r1 = (cc = 4, n1); inline int r2 = cc++; inline int r3 = cc > 0 ? say(1) : 2; inline int r4 = cc += 5; struct O { int v; operator int() const { return say(v); } }; inline O o{2}; inline int r5 = o; inline int r6 = -o; inline int r7 = o + 1; inline const int &r8 = o; inline long r9 = (long)new int(say(3)); inline int *r10 = &(cc = 9);
int main() { printf("main %d\n", cc); }

/* ci-run verdict: exit 0. An attribute after a structure's or a union's `}`: GNU's is the type's; C23's spelling aligns a variant of it alone (size 1 at alignment
   8, the tag itself at 1) and `[[gnu::packed]]` packs nothing. The numbers are gcc 15.2's; ci took both as GNU's until c-silent-3-1223. */
#define P __attribute__((packed))
typedef struct { char a; } [[gnu::aligned(8)]] R3, R4;
typedef struct { char a; int b; } [[gnu::packed]] R6;
typedef struct { char a; int b; } P [[gnu::aligned(8)]] R7;
typedef struct { char a; int b; } __attribute__((aligned(16))) [[gnu::aligned(8)]] R8;
struct s { char a; } [[gnu::aligned(8)]] v;
struct s2 { char a; } [[gnu::aligned(8)]];
struct t { char c; struct { char a; } [[gnu::aligned(8)]] m; char d; struct { char b; } [[gnu::aligned(8)]]; char e; };
typedef union { char a; } [[gnu::aligned(4)]] U;
struct w { char c; R3 x; char d; U u; };
int main(void) {
  int bad = 0;
#define W(t, s, a) bad += sizeof(t) != s || _Alignof(t) != a
  W(R3, 1, 8); W(R4, 1, 8); W(R6, 8, 4); W(R7, 5, 8); W(R8, 16, 8); W(v, 1, 8); W(struct s, 1, 1); W(struct s2, 1, 1); W(struct t, 24, 8); W(U, 1, 4); W(struct w, 16, 8);
  bad += (unsigned long)&v % 8 != 0;
  bad += __builtin_offsetof(struct t, m) != 8 || __builtin_offsetof(struct t, d) != 9 || __builtin_offsetof(struct t, b) != 16;
  return bad;
}

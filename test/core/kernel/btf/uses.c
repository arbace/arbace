/* kbtf-1226: which types a unit uses, as its debug information keeps them (doc/core/BTF.md). */
struct s_unused { int a; }; struct s_cast { int a; }; struct s_castp { int a; }; struct s_sizeof { int a; }; struct s_lit { int a; }; struct s_typeof { int a; };
struct s_undecl { int a; }; struct s_usedecl { int a; }; struct s_uninl { int a; }; struct s_inl { int a; }; struct s_inlloc { int a; }; struct s_loc { int a; }; struct s_locdead { int a; };
struct s_extused { int a; }; struct s_extunused { int a; }; struct s_statunused { int a; }; struct s_offs { int a; int b; }; struct s_alignof { int a; }; struct s_ret { int a; };
struct s_member { int a; }; struct s_viaptr { struct s_member *m; }; struct s_tdef { int a; }; struct s_vaarg { int a; }; struct s_choose { int a; }; struct s_dead { int a; };
struct s_chain { struct s_chained *c; }; struct s_chained { int q; }; struct s_memonly { int a; }; struct s_calls { int a; }; struct s_fnptr { int a; }; struct s_asm { int a; };
enum e_const { EC1, EC2 }; enum e_unused { EU }; enum { AN1 = 7, AN2 }; enum { ANU = 9 }; enum e_case { ECASE = 3 }; enum e_fwd; enum e_castc { ECAST }; enum e_size { ES = 11 };
typedef unsigned short td_unused; typedef unsigned short td_cast; typedef struct s_tdef td_struct; typedef long td_loc; typedef signed char td_sc_unused; typedef struct { long long x; } td_anon_unused;
extern void undecl(struct s_undecl *); extern void usedecl(struct s_usedecl *); extern struct s_ret *retdecl(void);
extern struct s_extused eu; extern struct s_extunused en; static struct s_statunused su;
static inline int uninl(struct s_uninl *p) { return p->a; }
static inline int inl(struct s_inl *p) { struct s_inlloc l = { p->a }; return l.a; }
char arr_enum[ES];
int main1(void *p, long n, enum e_fwd *ef) {
  struct s_loc loc = { 1 }; struct s_locdead *dead; td_loc tl = n; struct inner { int i; } in = { 3 };
  long r = ((struct s_castp *)p)->a + sizeof(struct s_sizeof) + (*(struct s_lit *)&(struct s_lit){ 2 }).a;
  __typeof__((struct s_typeof *)0) tp = p; r += tp->a; usedecl(p); r += eu.a + inl(p) + loc.a + (td_cast)n + tl + in.i;
  r += __builtin_offsetof(struct s_offs, b) + __alignof__(struct s_alignof) + EC2 + AN2 + ((struct s_viaptr *)p)->m->a;
  r += (long)retdecl() + ((td_struct *)p)->a; switch (n) { case ECASE: r++; }
  if (0) r += ((struct s_dead *)p)->a;
  r += ((struct s_chain *)p)->c->q + (int)(enum e_castc)n + ((int (*)(struct s_calls *))p)(0);
  return r; }

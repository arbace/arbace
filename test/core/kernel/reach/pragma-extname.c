/* keep: redefine_extname */
#pragma redefine_extname oldn newn
extern int oldn(int);
int f(int x) { return oldn(x); }

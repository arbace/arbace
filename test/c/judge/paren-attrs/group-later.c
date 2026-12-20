/* queue 873: a later declarator's leading attribute in a declaration that stays one (its specifiers define a type) is ci's too, and a member's after its declarator */
int a = 5;
int seven(void) { return 7; }
typedef struct { int x; } t1, __attribute__((aligned(16))) t2;
extern enum { F0 } f0, __attribute__((alias("a"))) b;
extern enum { G0 } g0, __attribute__((alias("seven"))) f(void);
struct s { char c; t2 b; };
struct m { struct { int x; } a, b __attribute__((aligned(16))), c; };
struct p { char z; struct { int x; } a __attribute__((packed)), b __attribute__((packed)); };
int main(void)
{
  if (sizeof(struct s) != 32) return 1;
  if ((int)b != 5) return 2;
  if ((int)f() != 7) return 3;
  if (__builtin_offsetof(struct m, b) != 16 || __builtin_offsetof(struct m, c) != 20) return 4;
  if (sizeof(struct p) != 9) return 5;
  return 0;
}

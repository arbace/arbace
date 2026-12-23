// C23's storage classes before a compound literal: with static (thread_local beside it or not) one object however often it is
// evaluated; with constexpr, or none, an object of its own each time in a function; register's has no address to give
struct s { int a, b; }; static int *file = &(int){5};
static int turn(int n), turn_member(int n), turn_thread(int n), turn_own(int n);
static int one(int *p, int n) { *p = n; if (n) turn(n - 1); return *p; }
static int turn(int n) { return one(&(static int){7}, n); }
static int member(int *p, int n) { *p = n; if (n) turn_member(n - 1); return *p; }
static int turn_member(int n) { return member(&(static struct s){1, 2}.b, n); }
static int thread(int *p, int n) { *p = n; if (n) turn_thread(n - 1); return *p; }
static int turn_thread(int n) { return thread(&(static thread_local int){7}, n); }
static int own(int *p, int n) { *p = n; if (n) turn_own(n - 1); return *p; }
static int turn_own(int n) { return own(&(int){7}, n); }
static int row(const int *p, int i) { return p[i]; }
static int fixed(const int *p) { return *p; }
static int whole(const int *p) { return *p; }
static int fields(const struct s *p) { return p->a * 10 + p->b; }
int main(void) { return !(turn(3) == 0 && turn_member(3) == 0 && turn_thread(3) == 0 && turn_own(3) == 3 && row((static int[3]){1, 2, 3}, 2) == 3
  && fixed(&(constexpr int){4}) == 4 && whole(file) == 5 && fields(&(constexpr struct s){6, 7}) == 67 && (register int){3} + 1 == 4); }

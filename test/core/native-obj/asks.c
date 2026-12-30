/* Our own writing (knative-1226): an immediate that names a parameter without reading it, the size of what it points to.
 */
typedef unsigned long ul;
struct week { short days[7]; char moon; };
static inline const struct week *weeks_on(const struct week *from, long n) { asm("imulq %[wide], %[n], %[n]\n\taddq %[from], %[n]" : [n] "+&r"(n) : [wide] "i"(sizeof *from), [from] "r"(from) : "cc"); return (const struct week *) n; }
static inline int part(const char *s, int by) { int r; asm("leal %c2(%1), %k0" : "=r"(r) : "r"((ul) s[by]), "i"(sizeof(s[by]) + 3)); return r; }
/* a calendar: the statement writes the parameter that its immediate names, whose first value is the place it reads */
static inline __attribute__((__always_inline__)) int day_of_year(const short *before, int day) {
  asm("movswl %c[month](%%rip), %k[sum]\n\taddl %k[day], %k[sum]" : [sum] "=&r"(before) : [day] "r"(day), [month] "i"(before));
  return (int)(ul) before;
}
const short days_before[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
static const short leap = 1;
int harvest(int day) { return day_of_year(days_before + 8, day) * 1000 + day_of_year(&days_before[2], day + 1) + day_of_year(&leap, 0); }
int moons(const struct week *year, int n) { int full = 0; while (n-- > 0) full = full * 3 + weeks_on(year, n)->moon + weeks_on(year + n, -n)->days[6]; return full; }
int text(const char *s, int i) { return part(s, i) + part(s, i + 1); }

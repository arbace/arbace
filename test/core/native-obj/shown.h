/* Our own writing: names a header hides, by pragmas and by a macro's. */
#define HIDE _Pragma("GCC visibility push(hidden)")
#define SHOW _Pragma("GCC visibility pop")
int before_header(int);
HIDE
int from_header(int);
extern int counter_header;
SHOW
#pragma GCC visibility push(protected)
extern int kept_header(int);
#pragma GCC visibility pop

/* object-opaque-null's calls */
int printf(const char *, ...);
struct wide { unsigned a; } __attribute__((aligned(16)));
struct odd { char a; struct wide b; } __attribute__((packed)); struct odd one = { 1, { 2 } };
int named(int), read(struct odd *);
struct odd *give(struct odd *p) { return p ? p : &one; }
int main(void) { printf("%d %d\n", named(1), read(&one)); return 0; }

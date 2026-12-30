/* Our own writing. */
int printf(const char *, ...);
struct item { long bytes; const char *what; long pence; }; struct offer { long bytes; const char *what; long pence, off; }; struct line { long bytes; const char *what; };
static struct offer bread __attribute__((section("receipt"), used)) = { sizeof(struct offer), "bread", 220, 20 };
static struct item salt __attribute__((section("receipt"), used)) = { sizeof(struct item), "salt", 90 };
extern const char __start_receipt[], __stop_receipt[]; long till(void); int fits(void); const char *who(void);
int main(void) { const char *p = __start_receipt; int n = 0; printf("%d bytes\n", (int)(__stop_receipt - __start_receipt));
  while (p < __stop_receipt) { const struct line *l = (const struct line *)p; if (l->bytes < 16 || l->bytes > 64) { printf("no line at %d\n", (int)(p - __start_receipt)); return 0; }
    printf("%d: %s\n", ++n, l->bytes == 64 ? p + 8 : l->what); p += l->bytes; }
  printf("%d %d %s\n", (int)till(), fits(), who()); return 0; }

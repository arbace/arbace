/* The structured dialect's regression cases (doc/core/SPEC.md §11.8): a unit of one translation unit, no main, judged by its
   fragment as musl's sources are (bin/core-kernel cstruct-sample). Each case is a cause found on musl's corpus. */
struct hdr { int len; };

/* A function pointer parameter declared twice, its parameters' names and lines differing (musl's src/network/netlink.c):
   the checker's function type keeps each declaration's parameter forms, which are no part of the type. */
static int walk(int (*cb)(void *ctx, struct hdr *h), void *ctx) { struct hdr h = { 1 }; return cb(ctx, &h); }

int enumerate(int (*cb)(void *c, struct hdr *hh), void *ctx) { return walk(cb, ctx); }

/* A store of a function pointer of another declaration (musl's src/regex/glob.c). */
static int ignore(const char *path, int err) { return 0; }

int run(int (*errfunc)(const char *p, int e)) { if (!errfunc) errfunc = ignore; return errfunc("", 0); }

/* NaN constants, a negative one by its sign bit (musl's src/math, x86_64's 0/0.0 a negative NaN): kept by their bits. */
double nan_pos(void) { return 0.0 / 0.0; }

double nan_neg(void) { return -(0.0 / 0.0); }

float nanf_neg(void) { return -(0.0f / 0.0f); }

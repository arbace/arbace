/* steps-arm64 PROGRAM NAME...: runs PROGRAM, of AArch64, one instruction at a time wherever it is in one of the functions NAME, and asks at each one the table (.eh_frame) that the
   program carries: where the frame ends, where the way back lies and whether it bears a signature, what the registers that a function gives back held in its caller. What was so it
   has seen itself where the function was entered (a64-unwind-1231). A program can't step itself on this machine, so this is another process, by ptrace: a breakpoint stands
   where each function begins and behind each call in one, single steps lead from there; what is outside runs freely. An exclusive load's way to its store, which no step
   survives, is one step. Status 99 at the first disagreement; else the file that STEPS_OUT names gets a line, STEPS steps in FUNCTIONS functions, and the status is the program's.
   The reader of the table is after DWARF 5, 6.4, and the DWARF for the Arm 64-bit Architecture, 4.4, and apart from walk.py's. */
#define _GNU_SOURCE
#include <elf.h>
#include <errno.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <unistd.h>

typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
enum { MANY = 4096, DEEP = 4096, KEPT = 11 /* x19 to x29 */ };
#define BRK 0xd4200000u
struct regs { u64 x[31], sp, pc, pstate; };
struct table { u64 from, to; const u8 *head, *head_end, *body, *body_end; u64 code; int64_t data; int met; const char *name; };
struct point { u64 at; u32 was; int in; };
static struct table tables[MANY]; static int table_count;
static struct point points[65536]; static int point_count;
static struct entered { u64 cfa, back, held[KEPT], wide[8]; struct table *t; } shadow[DEEP]; static int depth;
static u64 steps, functions, signed_steps, bare_steps, mask; static pid_t child;

static u64 leb(const u8 **p, int with_sign) {
  u64 v = 0; int s = 0; u8 c;
  do { c = *(*p)++; v |= (u64)(c & 127) << s; s += 7; } while (c & 128);
  if (with_sign && (c & 64) && s < 64) v |= ~0ull << s;
  return v;
}
static u32 word(const u8 *p) { u32 v; memcpy(&v, p, 4); return v; }
static void die(const char *why) { fprintf(stderr, "steps: %s: %s\n", why, strerror(errno)); if (child) kill(child, SIGKILL); exit(98); }
static void out(const char *why, u64 pc, u64 is, u64 told) {
  struct table *t = 0; for (int i = 0; i < table_count; i++) if (pc >= tables[i].from && pc < tables[i].to) t = &tables[i];
  fprintf(stderr, "steps: %s at %s+%#lx: %#lx, the table says %#lx\n", why, t ? t->name : "?", (long)(t ? pc - t->from : pc), (long)is, (long)told); kill(child, SIGKILL); exit(99);
}
static u64 cell(u64 at) { errno = 0; long v = ptrace(PTRACE_PEEKDATA, child, (void *)at, 0); if (errno) die("a cell that can't be read"); return v; }
static u32 code_at(u64 at) { u64 v = cell(at & ~7ull); return at & 4 ? v >> 32 : (u32)v; }
static void code_to(u64 at, u32 insn) {
  u64 v = cell(at & ~7ull); v = at & 4 ? (v & 0xffffffffull) | (u64)insn << 32 : (v & ~0xffffffffull) | insn;
  if (ptrace(PTRACE_POKETEXT, child, (void *)(at & ~7ull), (void *)v)) die("a breakpoint");
}
static struct regs get(void) { struct regs r; struct iovec v = {&r, sizeof r}; if (ptrace(PTRACE_GETREGSET, child, (void *)NT_PRSTATUS, &v)) die("the registers"); return r; }
static void wide(u64 *d) { struct { __uint128_t v[32]; u32 a, b, pad[2]; } f; struct iovec v = {&f, sizeof f}; if (ptrace(PTRACE_GETREGSET, child, (void *)NT_FPREGSET, &v)) die("the vector registers"); for (int i = 0; i < 8; i++) d[i] = (u64)f.v[8 + i]; }

struct row { int cfa_reg; int64_t cfa_off, at[32]; u8 told[32]; int sign; };
static void run(const struct table *t, const u8 *p, const u8 *end, u64 pc, struct row *r, const struct row *first) {
  static struct row stack[16]; int top = 0; u64 here = t->from;
  while (p < end) {
    u8 op = *p++, low = op & 63; u64 go = 0;
    if (op >> 6 == 1) go = low;
    else if (op >> 6 == 2) { r->at[low & 31] = (int64_t)leb(&p, 0) * t->data; r->told[low & 31] = 1; }
    else if (op >> 6 == 3) { r->at[low & 31] = first->at[low & 31]; r->told[low & 31] = first->told[low & 31]; }
    else switch (op) {
      case 0x00: break;
      case 0x02: go = *p++; break;
      case 0x03: go = p[0] | p[1] << 8; p += 2; break;
      case 0x04: go = word(p); p += 4; break;
      case 0x0a: stack[top++] = *r; break;
      case 0x0b: *r = stack[--top]; break;
      case 0x0c: r->cfa_reg = leb(&p, 0); r->cfa_off = leb(&p, 0); break;
      case 0x0d: r->cfa_reg = leb(&p, 0); break;
      case 0x0e: r->cfa_off = leb(&p, 0); break;
      case 0x2d: r->sign ^= 1; break;
      default: out("an operation of the table that is not known", pc, op, 0);
    }
    if (go) { here += go * t->code; if (here > pc) return; }
  }
}
static struct table *table_of(u64 pc) { for (int i = 0; i < table_count; i++) if (pc >= tables[i].from && pc < tables[i].to) return &tables[i]; return 0; }
static struct point *point_of(u64 pc) { for (int i = 0; i < point_count; i++) if (points[i].at == pc) return &points[i]; return 0; }
static void point(u64 at) {
  struct point *p = point_of(at); if (!p) { p = &points[point_count++]; p->at = at; p->was = code_at(at); p->in = 0; }
  if (!p->in) { code_to(at, BRK); p->in = 1; }
}
static void unpoint(struct point *p) { if (p && p->in) { code_to(p->at, p->was); p->in = 0; } }
static u32 true_code(u64 at) { struct point *p = point_of(at); return p ? p->was : code_at(at); }

static void look(const struct regs *g) {
  u64 pc = g->pc; struct table *t = table_of(pc);
  while (depth && g->sp >= shadow[depth - 1].cfa && !(t && t == shadow[depth - 1].t && g->sp == shadow[depth - 1].cfa && pc != shadow[depth - 1].back)) {
    struct entered *e = &shadow[--depth];
    if (pc == e->back && g->sp == e->cfa) {
      u64 d[8]; wide(d);
      for (int i = 0; i < KEPT; i++) if (g->x[19 + i] != e->held[i]) out("a function has not given back a register", pc, g->x[19 + i], e->held[i]);
      for (int i = 0; i < 8; i++) if (d[i] != e->wide[i]) out("a function has not given back a vector register", pc, d[i], e->wide[i]);
    }
  }
  if (!t) return;
  if (pc == t->from) { /* (come to by a call, not by a jump of its own) */
    if (!(depth && shadow[depth - 1].t == t && shadow[depth - 1].cfa == g->sp)) {
      if (depth == DEEP) die("too deep");
      struct entered *e = &shadow[depth++]; e->cfa = g->sp; e->back = g->x[30]; e->t = t; memcpy(e->held, &g->x[19], sizeof e->held); wide(e->wide);
      if (!t->met) { t->met = 1; functions++; }
    }
  }
  if (!depth || shadow[depth - 1].t != t) return;
  const struct entered *e = &shadow[depth - 1]; struct row r = {0}, first = {0}; struct table head = *t;
  head.from = pc; run(&head, t->head, t->head_end, pc, &r, &first); first = r; run(t, t->body, t->body_end, pc, &r, &first);
  u64 cfa = (r.cfa_reg == 31 ? g->sp : g->x[r.cfa_reg]) + r.cfa_off, back = r.told[30] ? cell(cfa + r.at[30]) : g->x[30];
  if (cfa != e->cfa) out("the frame's end", pc, e->cfa, cfa);
  if (r.sign) { signed_steps++; if (back == e->back) bare_steps++; back &= ~mask; }
  if (back != e->back) out(r.sign ? "the way back" : "the way back, which bears no signature by the table", pc, e->back, back);
  for (int i = 0; i < KEPT; i++) {
    u64 v = r.told[19 + i] ? cell(cfa + r.at[19 + i]) : g->x[19 + i];
    if (v != e->held[i]) { static char w[40]; snprintf(w, sizeof w, "the caller's x%d", 19 + i); out(w, pc, e->held[i], v); }
  }
  steps++;
}

static int exclusive(u32 i, int load) { return (i & 0x3f000000) == 0x08000000 && !(i & 1 << 23) && !!(i & 1 << 22) == load && ((i & 1 << 21) == 0 || i >> 31); }

static void tables_of(const char *path, char **names) {
  FILE *f = fopen(path, "rb"); if (!f) die(path);
  fseek(f, 0, SEEK_END); long n = ftell(f); u8 *b = malloc(n); rewind(f); if (fread(b, 1, n, f) != (size_t)n) die(path);
  fclose(f);
  Elf64_Ehdr *h = (void *)b; Elf64_Shdr *s = (void *)(b + h->e_shoff); const char *sn = (char *)b + s[h->e_shstrndx].sh_offset;
  if (h->e_type != ET_EXEC) { errno = 0; die("a program that stands anywhere"); }
  for (int i = 0; i < h->e_shnum; i++) if (!strcmp(sn + s[i].sh_name, ".eh_frame")) {
    const u8 *b0 = b + s[i].sh_offset, *end = b0 + s[i].sh_size;
    for (const u8 *p = b0; p < end && word(p); p += 4 + word(p)) {
      const u8 *id = p + 4; if (!word(id)) continue;
      const u8 *cie = id - word(id), *q = cie + 9; u64 from = s[i].sh_addr + (p + 8 - b0) + (int32_t)word(p + 8); const char *name = 0;
      for (int k = 0; k < h->e_shnum; k++) if (s[k].sh_type == SHT_SYMTAB) {
        Elf64_Sym *y = (void *)(b + s[k].sh_offset);
        for (u64 j = 0; j < s[k].sh_size / sizeof *y; j++) if ((y[j].st_info & 15) == STT_FUNC && y[j].st_value == from)
          for (char **w = names; *w; w++) if (!strcmp(*w, (char *)b + s[s[k].sh_link].sh_offset + y[j].st_name)) name = *w;
      }
      if (!name) continue;
      if (strcmp((const char *)q, "zR")) out("a table of a kind that is not known", 0, 0, 0);
      if (table_count == MANY) die("too many tables");
      struct table *t = &tables[table_count++]; t->name = name; q += 3; t->code = leb(&q, 0); t->data = leb(&q, 1); leb(&q, 0); u64 more = leb(&q, 0);
      if (more != 1 || *q != 0x1b) out("the table's addresses are of the kind", 0, *q, 0x1b);
      t->head = q + more; t->head_end = cie + 4 + word(cie); t->from = from; t->to = from + word(p + 12); q = p + 16; more = leb(&q, 0); t->body = q + more; t->body_end = p + 4 + word(p);
    }
  }
}

int main(int argc, char **argv) {
  int st, sig = 0; if (argc < 3) return 98;
  tables_of(argv[1], argv + 2); if (!table_count) { fprintf(stderr, "steps: no table of a function named\n"); return 99; }
  if (!(child = fork())) { ptrace(PTRACE_TRACEME, 0, 0, 0); execl(argv[1], argv[1], (char *)0); _exit(98); }
  if (waitpid(child, &st, 0) != child || !WIFSTOPPED(st)) die("the program doesn't start");
  ptrace(PTRACE_SETOPTIONS, child, 0, (void *)(long)PTRACE_O_EXITKILL);
  u64 m[2] = {0}; struct iovec v = {m, sizeof m}; if (!ptrace(PTRACE_GETREGSET, child, (void *)NT_ARM_PAC_MASK, &v)) mask = m[1];
  for (int i = 0; i < table_count; i++) { point(tables[i].from); for (u64 a = tables[i].from; a < tables[i].to; a += 4) { u32 c = true_code(a); if ((c >> 26 == 0x25 || (c & 0xfffffc1f) == 0xd63f0000) && a + 4 < tables[i].to) point(a + 4); /* (a call that ends its function has nothing behind it: what stands there is a neighbour's) */ } }
  for (int stepping = 0;;) {
    struct regs g = {0}; struct point *p = 0;
    if (stepping) { g = get(); p = point_of(g.pc); u32 c = true_code(g.pc);
      if (exclusive(c, 1)) { /* (to behind the store, or out where the way there branches) */
        struct point *gone[40]; int n = 0; unpoint(p);
        for (u64 a = g.pc + 4, e = a + 128; a < e; a += 4) { u32 i = true_code(a);
          if ((i & 0xff000010) == 0x54000000 || (i & 0x7e000000) == 0x34000000) { u64 to = a + 4 * (int64_t)((int32_t)(i << 8) >> 13); if (!point_of(to) || !point_of(to)->in) { point(to); gone[n++] = point_of(to); } }
          if (exclusive(i, 0)) { if (!point_of(a + 4) || !point_of(a + 4)->in) { point(a + 4); gone[n++] = point_of(a + 4); } break; } }
        if (ptrace(PTRACE_CONT, child, 0, 0) || waitpid(child, &st, 0) != child) die("an exclusive load");
        while (n) unpoint(gone[--n]);
        if (p) point(p->at);
        goto stopped; }
      unpoint(p); }
    if (ptrace(stepping ? PTRACE_SINGLESTEP : PTRACE_CONT, child, 0, (void *)(long)sig) || waitpid(child, &st, 0) != child) die("a step");
    if (p && !WIFEXITED(st) && !WIFSIGNALED(st)) point(p->at);
  stopped:
    sig = 0;
    if (WIFEXITED(st) || WIFSIGNALED(st)) break;
    g = get(); int s = WSTOPSIG(st);
    if (s != SIGTRAP) { sig = s; continue; }
    p = point_of(g.pc);
    if (!(p && p->in) && (true_code(g.pc) & 0xffe0001f) == BRK) { siginfo_t in; ptrace(PTRACE_GETSIGINFO, child, 0, &in); if (in.si_code == TRAP_BRKPT) { sig = SIGTRAP; continue; } }
    look(&g); stepping = table_of(g.pc) != 0;
  }
  if (mask && signed_steps >= 64 && bare_steps > signed_steps / 2) { fprintf(stderr, "steps: %lu of %lu ways back told to be signed bear no signature\n", (long)bare_steps, (long)signed_steps); return 99; }
  const char *n = getenv("STEPS_OUT"); FILE *f = n ? fopen(n, "w") : 0;
  if (f) { fprintf(f, "%lu steps in %lu functions", (long)steps, (long)functions); if (signed_steps) fprintf(f, ", %lu with a signed way back%s", (long)signed_steps, mask ? "" : " (which this processor doesn't sign)"); fputc('\n', f); fclose(f); }
  if (WIFSIGNALED(st)) { fprintf(stderr, "steps: the program ended by the signal %d\n", WTERMSIG(st)); return 128 + WTERMSIG(st); }
  return WEXITSTATUS(st);
}

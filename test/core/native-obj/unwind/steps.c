/* Linked into a program, it runs it one instruction at a time and asks at each one the table (.eh_frame) that the program carries: where the frame ends, where the way back
   lies, what the registers that a function gives back held in its caller. What was so it has seen itself where the function was entered (cfi-1229). Built without
   a table of its own. The first disagreement ends the program with status 99; else the file that STEPS_OUT names
   gets a line, STEPS steps in FUNCTIONS functions. The reader of the table is after DWARF 5, 6.4, and apart from walk.py's. */
#define _GNU_SOURCE
#include <link.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

enum { REGS = 17, DEEP = 512, MANY = 4096 };
static const int kept[6] = {3, 6, 12, 13, 14, 15};
static const char *const kept_name[6] = {"rbx", "rbp", "r12", "r13", "r14", "r15"};

struct table { uint64_t from, to; const uint8_t *head, *head_end, *body, *body_end; uint64_t code; int64_t data; int met; };
static struct table tables[MANY];
static int table_count;

struct entered { uint64_t cfa, back, held[6]; struct table *t; };
static struct entered shadow[DEEP];
static int depth;
static uint64_t steps, functions;

static uint64_t leb(const uint8_t **p, int with_sign) {
  uint64_t v = 0; int s = 0; uint8_t c;
  do { c = *(*p)++; v |= (uint64_t)(c & 127) << s; s += 7; } while (c & 128);
  if (with_sign && (c & 64) && s < 64) v |= ~0ull << s;
  return v;
}
static uint32_t word(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static void out(const char *why, const char *what, uint64_t at, uint64_t is, uint64_t told) {
  char b[200];
  int n = snprintf(b, sizeof b, "steps: %s %s at %#lx: %#lx, the table says %#lx\n", why, what, (long)at, (long)is, (long)told);
  if (write(2, b, n) < 0) _exit(98);
  _exit(99);
}

struct row { int cfa_reg; int64_t cfa_off; int64_t at[REGS]; uint8_t told[REGS]; };

static void run(const struct table *t, const uint8_t *p, const uint8_t *end, uint64_t pc, struct row *r, const struct row *first) {
  static struct row stack[16];
  int top = 0; uint64_t here = t->from;
  while (p < end) {
    uint8_t op = *p++, low = op & 63; uint64_t go = 0;
    if ((op >> 6) == 1) go = low;
    else if ((op >> 6) == 2) { r->at[low] = (int64_t)leb(&p, 0) * t->data; r->told[low] = 1; }
    else if ((op >> 6) == 3) { r->at[low] = first->at[low]; r->told[low] = first->told[low]; }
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
      default: out("an operation of the table that is not known", "", pc, op, 0);
    }
    if (go) { here += go * t->code; if (here > pc) return; }
  }
}

static struct table *table_of(uint64_t pc) {
  for (int i = 0; i < table_count; i++) if (pc >= tables[i].from && pc < tables[i].to) return &tables[i];
  return 0;
}

static uint64_t reg(const greg_t *g, int n) {
  static const int at[17] = {REG_RAX, REG_RDX, REG_RCX, REG_RBX, REG_RSI, REG_RDI, REG_RBP, REG_RSP, REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15, REG_RIP};
  return g[at[n]];
}

static void step(int sig, siginfo_t *info, void *u) {
  const greg_t *g = ((ucontext_t *)u)->uc_mcontext.gregs; uint64_t pc = g[REG_RIP], sp = g[REG_RSP];
  (void)sig; (void)info;
  while (depth && sp >= shadow[depth - 1].cfa) {
    struct entered *e = &shadow[--depth];
    if (pc == e->back && sp == e->cfa) for (int i = 0; i < 6; i++) if (reg(g, kept[i]) != e->held[i]) out("a function has not given back", kept_name[i], pc, reg(g, kept[i]), e->held[i]);
  }
  struct table *t = table_of(pc);
  if (!t) return;
  if (pc == t->from) {
    if (!(depth && shadow[depth - 1].cfa == sp + 8)) { if (depth == DEEP) out("too deep", "", pc, depth, 0); depth++; }
    struct entered *e = &shadow[depth - 1]; e->cfa = sp + 8; e->back = *(uint64_t *)sp; e->t = t;
    for (int i = 0; i < 6; i++) e->held[i] = reg(g, kept[i]);
    if (!t->met) { t->met = 1; functions++; }
  }
  if (!depth || shadow[depth - 1].t != t) return;
  const struct entered *e = &shadow[depth - 1]; struct row r, first;
  memset(&r, 0, sizeof r); memset(&first, 0, sizeof first);
  struct table head = *t; head.from = pc; run(&head, t->head, t->head_end, pc, &r, &first); first = r; run(t, t->body, t->body_end, pc, &r, &first);
  uint64_t cfa = reg(g, r.cfa_reg) + r.cfa_off;
  if (cfa != e->cfa) out("the frame's end", "", pc, e->cfa, cfa);
  if (!r.told[16] || *(uint64_t *)(cfa + r.at[16]) != e->back) out("the way back", "", pc, e->back, r.told[16]);
  for (int i = 0; i < 6; i++) {
    uint64_t v = r.told[kept[i]] ? *(uint64_t *)(cfa + r.at[kept[i]]) : reg(g, kept[i]);
    if (v != e->held[i]) out("the caller's", kept_name[i], pc, e->held[i], v);
  }
  steps++;
}

static int find(struct dl_phdr_info *in, size_t size, void *u) {
  (void)size; (void)u;
  for (int i = 0; i < in->dlpi_phnum; i++) if (in->dlpi_phdr[i].p_type == PT_GNU_EH_FRAME) {
    const uint8_t *h = (const uint8_t *)(in->dlpi_addr + in->dlpi_phdr[i].p_vaddr);
    if (h[1] != 0x1b) out("the header's pointer is of the kind", "", 0, h[1], 0x1b);
    for (const uint8_t *p = h + 4 + (int32_t)word(h + 4); word(p); p += 4 + word(p)) {
      const uint8_t *id = p + 4; if (!word(id)) continue;
      const uint8_t *cie = id - word(id), *q = cie + 9; struct table *t = &tables[table_count++];
      if (table_count == MANY || strcmp((const char *)q, "zR")) out("a table of a kind that is not known", (const char *)q, 0, 0, 0);
      q += 3; t->code = leb(&q, 0); t->data = leb(&q, 1); leb(&q, 0); uint64_t more = leb(&q, 0); if (more != 1 || *q != 0x1b) out("the table's addresses are of the kind", "", 0, *q, 0x1b);
      t->head = q + more; t->head_end = cie + 4 + word(cie);
      t->from = (uint64_t)(p + 8) + (int32_t)word(p + 8); t->to = t->from + word(p + 12);
      q = p + 16; more = leb(&q, 0); t->body = q + more; t->body_end = p + 4 + word(p);
    }
  }
  return 1; /* the program alone, the first */
}

static void stop(int turn) {
  uint64_t f; __asm__ volatile("pushfq; popq %0" : "=r"(f)); f = turn ? f | 0x100 : f & ~0x100ull; __asm__ volatile("pushq %0; popfq" : : "r"(f) : "cc");
}
__attribute__((constructor)) static void begin(void) {
  struct sigaction a; memset(&a, 0, sizeof a); a.sa_sigaction = step; a.sa_flags = SA_SIGINFO;
  dl_iterate_phdr(find, 0); sigaction(SIGTRAP, &a, 0); stop(1);
}
__attribute__((destructor)) static void end(void) {
  stop(0); const char *n = getenv("STEPS_OUT"); FILE *f = n ? fopen(n, "w") : 0;
  if (f) { fprintf(f, "%lu steps in %lu functions\n", (long)steps, (long)functions); fclose(f); }
}

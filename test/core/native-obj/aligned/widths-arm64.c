/* widths-arm64 PROGRAM NAME OFFSET SIZE: runs PROGRAM, of AArch64, one instruction at a time, and asks of each load and store of the SIZE bytes of code that the function NAME stands at
   OFFSET of whether its address is a multiple of its width: what -mstrict-align promises, which a user's program can't have the processor ask (SCTLR_EL1.A). Status 99 at the first that
   isn't one; else the file that WIDTHS_OUT names gets a line, and the status is the program's. No exclusive load survives a step: a program of these has none. */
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
struct regs { u64 x[31], sp, pc, pstate; };
static pid_t child; static u64 total[4], loose[4];

static void die(const char *why) { fprintf(stderr, "widths: %s: %s\n", why, strerror(errno)); if (child) kill(child, SIGKILL); exit(98); }
static u64 place(const char *path, const char *name) {
  FILE *f = fopen(path, "rb"); if (!f) die(path);
  fseek(f, 0, SEEK_END); long n = ftell(f); u8 *b = malloc(n); rewind(f); if (fread(b, 1, n, f) != (size_t)n) die(path);
  fclose(f);
  Elf64_Ehdr *h = (void *)b; Elf64_Shdr *s = (void *)(b + h->e_shoff); errno = 0; if (h->e_type != ET_EXEC) die("a program that stands anywhere");
  for (int k = 0; k < h->e_shnum; k++) if (s[k].sh_type == SHT_SYMTAB) {
    Elf64_Sym *y = (void *)(b + s[k].sh_offset);
    for (u64 j = 0; j < s[k].sh_size / sizeof *y; j++) if ((y[j].st_info & 15) == STT_FUNC && !strcmp((char *)b + s[s[k].sh_link].sh_offset + y[j].st_name, name)) return y[j].st_value;
  }
  die("no such function"); return 0;
}
static u64 of(const struct regs *g, int r) { return r == 31 ? g->sp : g->x[r]; }
/* the width of the access I makes, 0 of none, and its address; a pair's is that of one of the two */
static int access_of(const struct regs *g, u32 i, u64 *at) {
  int n = i >> 5 & 31, size = i >> 30; u64 base = of(g, n);
  if ((i & 0x3a000000) == 0x28000000) { if (i >> 26 & 1) return -1; int w = size == 2 ? 8 : 4; int64_t d = (int64_t)((int32_t)(i << 10) >> 25) * w; *at = (i >> 23 & 3) == 1 ? base : base + d; return w; }
  if ((i & 0x3b000000) == 0x18000000) { *at = g->pc + 4 * (int64_t)((int32_t)(i << 8) >> 13); return i >> 26 & 1 ? -1 : size == 1 ? 8 : size == 3 ? 0 : 4; }
  if ((i & 0x3f000000) == 0x08000000) { *at = base; return 1 << size; }
  if ((i & 0x3a000000) != 0x38000000) return 0;
  if (i >> 26 & 1) return -1;
  if (size == 3 && (i >> 22 & 3) == 2 && (i >> 24 & 1 || (i >> 10 & 3) != 1)) return 0; /* (prfm) */
  if (i >> 24 & 1) *at = base + ((u64)(i >> 10 & 4095) << size);
  else if (!(i >> 21 & 1)) *at = (i >> 10 & 3) == 1 ? base : base + (int64_t)((int32_t)(i << 11) >> 23);
  else if ((i >> 10 & 3) == 2) {
    int m = i >> 16 & 31, how = i >> 13 & 7; u64 x = m == 31 ? 0 : g->x[m]; if (how == 2) x = (u32)x; else if (how == 6) x = (int64_t)(int32_t)x;
    *at = base + (x << (i >> 12 & 1 ? size : 0)); }
  else *at = base;
  return 1 << size;
}

int main(int argc, char **argv) {
  int st, sig = 0; if (argc != 5) return 98;
  u64 from = place(argv[1], argv[2]) - strtoul(argv[3], 0, 0), to = from + strtoul(argv[4], 0, 0), all = 0;
  if (!(child = fork())) { ptrace(PTRACE_TRACEME, 0, 0, 0); execl(argv[1], argv[1], (char *)0); _exit(98); }
  if (waitpid(child, &st, 0) != child || !WIFSTOPPED(st)) die("the program doesn't start");
  ptrace(PTRACE_SETOPTIONS, child, 0, (void *)(long)PTRACE_O_EXITKILL);
  for (;;) {
    struct regs g; struct iovec v = {&g, sizeof g}; if (ptrace(PTRACE_GETREGSET, child, (void *)NT_PRSTATUS, &v)) die("the registers");
    if (g.pc >= from && g.pc < to) {
      errno = 0; u64 c = ptrace(PTRACE_PEEKTEXT, child, (void *)(g.pc & ~7ull), 0), at = 0; if (errno) die("the code"); u32 i = g.pc & 4 ? c >> 32 : (u32)c;
      int w = access_of(&g, i, &at);
      if (w < 0) { fprintf(stderr, "widths: a vector register at %#lx\n", (long)(g.pc - from)); kill(child, SIGKILL); return 99; }
      if (w) { if (at % w) { fprintf(stderr, "widths: %d bytes at %#lx, code %#lx\n", w, (long)at, (long)(g.pc - from)); kill(child, SIGKILL); return 99; }
        int k = __builtin_ctz(w); total[k]++; all++; if (at % 8) loose[k]++; }
    }
    if (ptrace(PTRACE_SINGLESTEP, child, 0, (void *)(long)sig) || waitpid(child, &st, 0) != child) die("a step");
    if (WIFEXITED(st) || WIFSIGNALED(st)) break;
    sig = WSTOPSIG(st) == SIGTRAP ? 0 : WSTOPSIG(st);
  }
  const char *n = getenv("WIDTHS_OUT"); FILE *f = n ? fopen(n, "w") : 0;
  if (f) { fprintf(f, "%lu loads and stores, %lu of 8 bytes, %lu of 4, %lu of 2, %lu of 1, each at a multiple of its width; %lu at none of 8\n", (long)all, (long)total[3], (long)total[2], (long)total[1], (long)total[0], (long)(loose[0] + loose[1] + loose[2])); fclose(f); }
  if (WIFSIGNALED(st)) { fprintf(stderr, "widths: the program ended by the signal %d\n", WTERMSIG(st)); return 128 + WTERMSIG(st); }
  return WEXITSTATUS(st);
}

/* The options that ask gcc for something in the code which c2r's Rust text does not say (doc/core/SPEC.md §15.64): c2r reads the unit with them,
   prints it as without, and names each one that stands, a family's last spelling, in objects.tsv. Judged against gcc's object of this file, built
   with the same options, and by the names. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-stack-protector -fcf-protection=branch -fno-jump-tables -mindirect-branch=thunk-inline -mindirect-branch=keep -fpatchable-function-entry=4,2 -fstack-protector-strong -fzero-call-used-regs=used-gpr -mharden-sls=all -mno-red-zone -fno-delete-null-pointer-checks -ffixed-r12 -fcommon -fno-common -fno-omit-frame-pointer -fno-stack-clash-protection -fconserve-stack */
/* c2r-only: -fplugin=./scripts/gcc-plugins/latent_entropy_plugin.so */
/* c2r-options: -fcf-protection=branch -fno-jump-tables -fpatchable-function-entry=4,2 -fstack-protector-strong -fzero-call-used-regs=used-gpr -mharden-sls=all -mno-red-zone -fno-delete-null-pointer-checks -ffixed-r12 -fno-omit-frame-pointer -fno-stack-clash-protection -fconserve-stack -fplugin=./scripts/gcc-plugins/latent_entropy_plugin.so */
/* c2r-mutant: options-first */
/* c2r-mutant: options-code */

extern void fill(char *p, int n);
static int one(int v) { return v + 1; }
int (*through)(int) = one;
int sum(int n) {
  char room[24];
  int s = 0;
  fill(room, 24);
  for (int i = 0; i < 24; i++) s += room[i];
  return s + through(n);
}
int pick(int v) {
  switch (v) { case 0: return 11; case 1: return 7; case 2: return 13; case 3: return 2; case 4: return 99; case 5: return 1; default: return v * 3; }
}

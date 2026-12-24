/* ci-run verdict: exit 0. The auxiliary vector (getauxval) gives the ids the calls give, AT_SECURE, a program header, the page size, 16 random
   bytes and the name run; getresuid and getresgid the three ids (c-silent-3-1223: the first were absent, so 0 and ENOENT whoever
   ran it, and the calls ENOSYS). */
#define _GNU_SOURCE
#include <elf.h>
#include <errno.h>
#include <string.h>
#include <sys/auxv.h>
#include <unistd.h>
int main(int argc, char **argv) {
  int bad = 0;
  uid_t r = -2, e = -2, s = -2;
  gid_t rg = -2, eg = -2, sg = -2;
#define V(k, x) (errno = 0, bad += getauxval(k) != (unsigned long)(x) || errno)
  V(AT_UID, getuid()), V(AT_EUID, geteuid()), V(AT_GID, getgid()), V(AT_EGID, getegid());
  V(AT_SECURE, getuid() != geteuid() || getgid() != getegid());
  V(AT_PAGESZ, sysconf(_SC_PAGESIZE)), V(AT_PHENT, sizeof(Elf64_Phdr));
  bad += !getauxval(AT_PHDR) || !getauxval(AT_PHNUM) || !getauxval(AT_RANDOM);
  bad += !getauxval(AT_EXECFN) || strcmp((char *)getauxval(AT_EXECFN), argv[0]);
  bad += getresuid(&r, &e, &s) || r != getuid() || e != geteuid() || s != e;
  bad += getresgid(&rg, &eg, &sg) || rg != getgid() || eg != getegid() || sg != eg;
  errno = 0;
  bad += getauxval(12345) != 0 || errno != ENOENT;
  return bad;
}

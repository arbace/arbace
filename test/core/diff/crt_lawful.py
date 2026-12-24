#!/usr/bin/env python3
"""Whether a file of gen_crt.py's programs may be run as root on this host (crt-diff-1224; doc/core/SPEC.md 50.1): bin/lib/core/crt-diff
asks before it compiles one. The text is held to lists of what may stand in it, not of what may not: a call, a name or a form that the generator
learns is refused until it is written here.

  crt_lawful.py FILE        0, or 1 with the first thing that is not on the lists
  crt_lawful.py --controls FILE    each text of UNLAWFUL, put into FILE's first program, must be refused, and FILE itself not
"""
import importlib.util
import os
import re
import sys

# every function that a program's body calls: libc's, and the prelude's (gen_crt.PRELUDE, which is held to be the generator's own, byte for byte)
CALLS = set("""T act alarm altstack bytes close closes copy_file_range dup dup2 dup3 eintr en epoll_create1 eventfd faccessat fallocate fcntl fdatasync
flock fstat fstatat fsync ftruncate getitimer getpid grow hole if ioctl isatty kill link linkat ls lseek lstat madvise map mask memset mkdir mkdirat msync
open openat out peek pending pipes poke polls prd prot prv pwrite pwv raise rd readlink readlinkat rename renameat2 rmdir rv sel setitimer shows sigqueue
sizeof socketpair spawn stat suspend symlink threads timedwait told truncate umask unlink unlinkat waitid waitpid waits wr write wv""".split())
# its other names; a constant is in capitals
NAMES = set("""alt errno f flock i int it_value itimerval l l_len l_start l_type l_whence long longname m ml n o off_t p sigval sival_int size_t sizeof st static stepno
struct t tv_sec tv_usec union void""".split())
FILLS = "open openat dup dup2 dup3 fcntl epoll_create1 eventfd".split()  # what may be put in f[K]
FD0 = "close dup dup2 dup3 fcntl lseek ftruncate flock ioctl fstat fsync fdatasync isatty fallocate copy_file_range pwrite write".split()
FD = re.compile(r"f\[[0-7]\]|p\[[01]\]|-1|99|4\d|1 << 30")  # a descriptor that is never 0 to 2
SECOND = {  # the second argument of the calls that ask for something by a number
    "fcntl": "F_DUPFD F_DUPFD_CLOEXEC F_GETFD F_SETFD F_GETFL F_SETFL F_GETLK F_SETLK 9999".split(),
    "ioctl": ["FIONREAD"],
}
PATHS = {"open": [0], "stat": [0], "lstat": [0], "link": [0, 1], "symlink": [0, 1], "rename": [0, 1], "unlink": [0], "mkdir": [0], "rmdir": [0],
         "truncate": [0], "readlink": [0], "openat": [1], "fstatat": [1], "faccessat": [1], "mkdirat": [1], "unlinkat": [1], "readlinkat": [1],
         "linkat": [1, 3], "renameat2": [1, 3]}  # where a path stands: a string, or the prelude's long name
WORD = r"[A-Za-z_]\w*"


def args(b, i):
    """The arguments of the call whose ( ends at i."""
    d, o, s = 0, [], i
    while i < len(b):
        c = b[i]
        if c in "([{":
            d += 1
        elif c in ")]}":
            if d == 0:
                return o + [b[s:i].strip()]
            d -= 1
        elif c == "," and d == 0:
            o.append(b[s:i].strip())
            s = i + 1
        i += 1
    return o + [b[s:].strip()]


def fault(text, gen):
    """What in text is not lawful, or None."""
    if not text.startswith(gen.PRELUDE):
        return "the prelude is not the generator's"
    text = text[len(gen.PRELUDE):]
    if not text.startswith("/* seed "):
        return "no program after the prelude"
    at = text.find("\nint main")
    if at < 0:
        return "no main"
    b, last = text[:at + 1], text[at + 1:]
    seeds = [int(x) for x in re.findall(r"^/\* seed (\d+), family [a-z]+ \*/$", b, re.M)]
    tail = gen.MAIN % (seeds[0], "".join("  case %d: p%d(); break;\n" % (s, s) for s in seeds)) if seeds else ""
    if last != tail.lstrip("\n"):
        return "main is not the generator's"
    b = re.sub(r"^/\* seed \d+, family [a-z]+ \*/$", "", b, flags=re.M)
    for x in ("\\", "#", "'", "/*", "//", "%:", "??"):
        if x in re.sub(r'"[^"\n]*"', '""', b) or x == "\\" and x in b:
            return "%s in a body" % x
    for s in re.findall(r'"([^"\n]*)"', b):
        if s.startswith("/") or ".." in s:
            return 'the string "%s"' % s
    b = re.sub(r'"[^"\n]*"', '""', b)
    if '"' in b.replace('""', "") or re.search(r'""\s*""', b):
        return "strings side by side"
    if re.search(r"[)\]]\s*\(", b):
        return "a call of what is no name"
    for x in re.finditer(r"(?<![\w.])(%s)(\s*\()?" % WORD, b):
        w = x.group(1)
        if re.fullmatch(r"p\d+", w):
            if not x.group(2) or not b[:x.start()].endswith("static void "):
                return "%s called" % w
        elif x.group(2):
            if w not in CALLS:
                return "a call of %s" % w
        elif w in ("f", "p") and not re.match(r"\s*\[", b[x.end():]) and not (w == "p" and b[x.end():x.end() + 1] == ")"):
            return "%s without an index" % w
        elif w not in NAMES and not (w == w.upper() and re.search("[A-Z]", w)):
            return "the name %s" % w
    for x in re.finditer(r"\.\s*(%s)" % WORD, b):
        if x.group(1) not in NAMES:
            return "the field %s" % x.group(1)
    for x in re.finditer(r"\b(%s)\s*\(" % WORD, b):
        w, a = x.group(1), args(b, x.end())
        if w in ("kill", "sigqueue") and a[0] != "getpid()":
            return "%s of %s" % (w, a[0])
        if w in FD0 and not FD.fullmatch(a[0]):
            return "%s of the descriptor %s" % (w, a[0])
        if w in ("dup2", "dup3") and not FD.fullmatch(a[1]):
            return "%s to the descriptor %s" % (w, a[1])
        if w == "copy_file_range" and not FD.fullmatch(a[2]):
            return "copy_file_range to the descriptor %s" % a[2]
        if w in SECOND and a[1] not in SECOND[w]:
            return "%s's %s" % (w, a[1])
        for k in PATHS.get(w, []):
            if a[k] not in ('""', "longname"):
                return "%s of the path %s" % (w, a[k])
    if re.search(r"&\s*[fp]\b", b):
        return "a descriptor's address"
    for x in re.finditer(r"\b[fp]\s*\[[^\]]*\]\s*=\s*(?!=)([^;]*)", b):
        c = re.match(r"(%s)\s*\(" % WORD, x.group(1))
        if not (c and c.group(1) in FILLS or x.group(1) in ("p[0]", "{-1, -1}")):
            return "%s put where a descriptor is" % x.group(1)
    return None


UNLAWFUL = [
    "kill (1, 9);", "(kill)(1, 9);", "kill(-1, 9);", "sigqueue(1, 9, (union sigval){0});", "dup2(f[0], 1);", "dup3(f[0], 0, 0);", "dup2(f[0], 3 - 2);",
    "close(1);", "close(0x1);", "f[0] = 1;", "*f = 1;", "{ int *n = &f[0]; *n = 1; }", "ftruncate(0, 0);", "copy_file_range(f[0], 0, 1, 0, 9, 0);", "fcntl(f[0], F_SETOWN, 1);", "fchmod(f[0], 0);", "chmod(\"a\", 0);", "chown(\"a\", 1, 1);",
    "mknod(\"a\", 0, 0);", "mount(0, 0, 0, 0, 0);", "syscall(62, 1, 9);", "fexecve(f[0], 0, 0);", "execve(\"a\", 0, 0);", "fork();", "ptrace(0, 0, 0, 0);",
    "setrlimit(7, 0);", "sethostname(\"a\", 1);", "clock_settime(0, 0);", "acct(0);", "reboot(0);", "setuid(1);", "unlink(\"/a\");", "unlink(\"../a\");",
    "unlink(\".\" \"./a\");", "unlink(\"\\x2fa\");", "{ int n[2] = {47}; unlink(n); }", "{ char n[2] = {47, 0}; unlink(n); }", "act(\"a\", SIGUSR1, reboot);",
    "asm(\"syscall\");", "\n#define out system\n", "ioctl(f[0], TIOCSTI, 0);", "{ int n[2] = {47}; openat(-1, n, 0); }", "%:define out system\n", "p1();", "T(0) /* */;",
]


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    spec = importlib.util.spec_from_file_location("gen_crt", os.path.join(here, "gen_crt.py"))
    gen = importlib.util.module_from_spec(spec)
    sys.dont_write_bytecode = True
    spec.loader.exec_module(gen)
    text = open(sys.argv[-1]).read()
    why = fault(text, gen)
    if why:
        print("crt_lawful: %s" % why)
        return 1
    if sys.argv[1] != "--controls":
        return 0
    at, bad = text.index("{\n", text.index("/* seed ")) + 2, 0
    for u in UNLAWFUL + [None]:
        t = text[:at] + u + "\n" + text[at:] if u else "  case 0: system(0);\n  case ".join(text.rsplit("  case ", 1))
        why = fault(t, gen)
        print("   %s   %s: %s" % ("ok" if why else "FAIL", " ".join((u or "main changed").split()), why))
        bad += not why
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

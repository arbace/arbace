#!/usr/bin/env python3
"""What a start of an executable costs, two or more of them beside each other:

    python3 tools/startcost/startcost.py BEFORE AFTER

BEFORE and AFTER are executables (arbace), run in turns so that the host's load falls on both. Three programs: nothing (-e nil), a small script that
allocates, and the Lisp machine's smallest tool (its archive of one file, init/cpio.ae; LISPM names its checkout, ../lisp-machine beside this
repository's main checkout otherwise; left out and said so when there is none). A line each: the wall time, the processor's time (user and system) and the part of it in
the kernel, medians of RUNS (20) starts in ms, with the least in brackets; the page faults; the most memory; the collections (GODEBUG=gctrace=1, one start more).
Then, for -e nil, where the processor's time goes: samples of 1 ms with their functions (perf_event_open, the kernel's own clock; TOP functions, 12, SAMPLE=0
leaves it out). A status other than 0 is an error, not a measurement. TMPDIR is a directory of this run's own in the checkout's .tmp, removed at the end.
"""
import bisect, ctypes, mmap, os, re, resource, shutil, statistics, struct, subprocess, sys, tempfile, time
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RUNS = int(os.environ.get("RUNS", "20"))
TOP = int(os.environ.get("TOP", "12"))


def lispm():
    if "LISPM" in os.environ:
        return os.environ["LISPM"]
    git = subprocess.run(["git", "-C", ROOT, "rev-parse", "--path-format=absolute", "--git-common-dir"], capture_output=True, text=True).stdout.strip()
    return os.path.join(os.path.dirname(os.path.dirname(git)), "lisp-machine") if git else ""


def once(cmd, env):
    """(wall, processor, kernel) in ms, faults, most memory in MB, of one start."""
    t = time.monotonic()
    p = subprocess.Popen(cmd, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    _, st, r = os.wait4(p.pid, 0)
    wall = time.monotonic() - t
    p.returncode = os.waitstatus_to_exitcode(st)
    if p.returncode:
        sys.exit(f"startcost: status {p.returncode}: {' '.join(cmd)}")
    return wall * 1e3, (r.ru_utime + r.ru_stime) * 1e3, r.ru_stime * 1e3, r.ru_minflt, r.ru_maxrss / 1024


def samples(cmd, env, runs):
    """The addresses, one a ms of processor time, of RUNS starts and all their threads."""
    nr = {"x86_64": 298, "aarch64": 241}[os.uname().machine]
    libc, pages, out = ctypes.CDLL(None, use_errno=True), 64, []
    size = pages * mmap.PAGESIZE
    a = bytearray(128)  # perf_event_attr: the software cpu clock, a sample a ms with its address; disabled, inherited, on from exec
    struct.pack_into("<IIQQQQQ", a, 0, 1, 128, 0, 1000000, 1, 0, 1 | 1 << 1 | 1 << 12)
    for _ in range(runs):
        r, w = os.pipe()
        pid = os.fork()
        if pid == 0:
            try:
                os.close(w)
                if os.read(r, 1) == b"x":
                    null = os.open(os.devnull, os.O_RDWR)
                    for fd in 0, 1, 2:
                        os.dup2(null, fd)
                    os.execve(cmd[0], cmd, env)
            finally:
                os._exit(127)
        os.close(r)
        rings, err = [], 0
        for c in range(os.cpu_count()):
            fd = libc.syscall(nr, bytes(a), pid, c, -1, 8)
            if fd < 0:
                err = ctypes.get_errno()
                break
            rings.append((fd, mmap.mmap(fd, mmap.PAGESIZE + size)))
        if not err:
            os.write(w, b"x")
        os.close(w)
        _, st = os.waitpid(pid, 0)
        for fd, m in rings:
            head, p = struct.unpack_from("<Q", m, 1024)[0], 0
            if head > size:
                err = err or "a ring of samples ran over"
            while not err and p < head:
                kind, _, n = struct.unpack_from("<IHH", m, mmap.PAGESIZE + p)
                if kind == 9:
                    out.append(struct.unpack_from("<Q", m, mmap.PAGESIZE + p + 8)[0])
                p += n
            m.close()
            os.close(fd)
        if err or st:
            print(f"  no samples: {os.strerror(err) if isinstance(err, int) and err else err or 'the program failed'}")
            return None
    return out


def names(exe):
    """A function from an address to its function's name, by the executable's own table (.gopclntab)."""
    with open(exe, "rb") as f:
        e = mmap.mmap(f.fileno(), 0, prot=mmap.PROT_READ)
    shoff, (n, strs) = struct.unpack_from("<Q", e, 40)[0], struct.unpack_from("<HH", e, 60)
    heads = [struct.unpack_from("<IIQQQQ", e, shoff + 64 * i) for i in range(n)]
    text_of = lambda at: e[at:e.find(b"\0", at)].decode("utf8", "replace")
    sec = {text_of(heads[strs][4] + h[0]): h for h in heads}
    b, text, end = sec[".gopclntab"][4], sec[".text"][3], sec[".text"][3] + sec[".text"][5]
    count, _, _, fnames, _, _, _, ftab = struct.unpack_from("<8Q", e, b + 8)
    at = [struct.unpack_from("<II", e, b + ftab + 8 * i) for i in range(count)]
    starts = [x[0] for x in at]

    def name(ip):
        if ip >= 1 << 63:
            return "(kernel)"
        if not text <= ip < end:
            return "(elsewhere)"
        return text_of(b + fnames + struct.unpack_from("<i", e, b + ftab + at[bisect.bisect_right(starts, ip - text) - 1][1] + 4)[0])

    return name


def main(exes):
    if not exes or exes[0].startswith("-"):
        sys.exit(__doc__)
    exes = [os.path.realpath(x) for x in exes]
    os.makedirs(os.path.join(ROOT, ".tmp"), exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="startcost.", dir=os.path.join(ROOT, ".tmp"))
    try:
        env = {**os.environ, "TMPDIR": tmp}
        small = os.path.join(tmp, "small.ae")
        with open(small, "w") as f:
            f.write("(println (reduce + (map (fn [i] (count (vec (range 100)))) (range 100000))))\n")
        progs = [("-e nil", ["-e", "nil"]), ("a small script", [small])]
        cpio = os.path.join(lispm(), "init/cpio.ae")
        if os.path.exists(cpio):
            tool = os.path.join(tmp, "archive.ae")
            with open(tool, "w") as f:
                f.write(f'(load-file "{cpio}")\n(cpio/alone "{small}" "{tmp}/out.cpio")\n')
            progs.append(("the machine's archive", [tool]))
        else:
            print("no checkout of the Lisp machine (LISPM): its tool is left out")
        for i, x in enumerate(exes):
            print(f"{chr(65 + i)} = {x}")
        print(f"{RUNS} starts each, medians (least), load {os.getloadavg()[0]:.0f}")
        for what, args in progs:
            got = [[] for _ in exes]
            for _ in range(RUNS):
                for x, g in zip(exes, got):
                    g.append(once([x] + args, env))
            for i, (x, g) in enumerate(zip(exes, got)):
                wall, cpu, kern, faults, mem = zip(*g)
                said = subprocess.run([x] + args, env={**env, "GODEBUG": "gctrace=1"}, stdin=subprocess.DEVNULL, capture_output=True).stderr
                gcs = len(re.findall(rb"^gc \d+ @", said, re.M))
                f = lambda v: f"{statistics.median(v):6.0f} ({min(v):.0f})"
                print(f"{what:22} {chr(65 + i)}  wall {f(wall)}  cpu {f(cpu)}  kernel {f(kern)}  faults {statistics.median(faults):.0f}  {max(mem):.0f} MB  collections {gcs}")
        if os.environ.get("SAMPLE") != "0":
            for i, x in enumerate(exes):
                ips = samples([x, "-e", "nil"], env, RUNS)
                if ips is None:
                    return
                flat = Counter(map(names(x), ips))
                print(f"{chr(65 + i)}: -e nil, {len(ips) / RUNS:.0f} ms of the processor a start, by function:")
                for k, v in flat.most_common(TOP):
                    print(f"  {v / RUNS:7.1f}  {k[:140]}")
    finally:
        shutil.rmtree(tmp)


main(sys.argv[1:])

# macho.py FILE ENTITLEMENTS.plist: what a Mac will look at in the program, read here without one: the load commands, the libraries and what is
# bound from them, the way from the program's calls of dlopen, dlsym and dlerror to their places, and the signature, each hash computed again.
# Shares no code with the signer. Prints the facts; "FAIL: ..." and status 1 for each thing that isn't as it must be.
import hashlib, plistlib, re, struct, sys

path, plist = sys.argv[1], open(sys.argv[2], "rb").read()
b = open(path, "rb").read()
bad = []


def must(ok, what):
    if not ok:
        bad.append(what)
        print("FAIL: " + what)


def le(f, at): return struct.unpack_from("<" + f, b, at)
def cstr(at): return b[at:b.index(0, at)].decode()


magic, cpu, sub, ftype, ncmds, size, flags, _ = le("8I", 0)
must((magic, cpu, sub, ftype) == (0xFEEDFACF, 0x0100000C, 0, 2), "a 64-bit executable for arm64")
must(flags & 0x200000, "position independent")
segs, sects, libs, cmds, at = [], [], [], {}, 32
for _ in range(ncmds):
    c, n = le("2I", at)
    must(n >= 8 and n % 8 == 0, "a load command's size at %#x" % at)
    cmds.setdefault(c, []).append(at)
    if c == 0x19:
        name = b[at + 8:at + 24].rstrip(b"\0").decode()
        vm, vs, fo, fs, mx, ini, ns, _ = le("4Q4I", at + 24)
        segs.append((name, vm, vs, fo, fs, ini))
        for k in range(ns):
            s = at + 72 + 80 * k
            sects.append((b[s:s + 16].rstrip(b"\0").decode(),) + le("2QI", s + 32))
    elif c == 0xC:
        libs.append(cstr(at + le("I", at + 8)[0]))
    at += n
must(at == 32 + size, "the load commands' sizes add up")
must(set(cmds) <= {0x19, 0x32, 0x80000028, 0x80000022, 0x2, 0xB, 0xE, 0xC, 0x1B, 0x1D}, "no load command unknown to this reader: %s" % [hex(c) for c in cmds])
for c in (0x32, 0x80000028, 0x80000022, 0x2, 0xB, 0xE, 0x1B, 0x1D):
    must(len(cmds.get(c, [])) == 1, "one load command %#x" % c)

plat, minos, sdk = le("3I", cmds[0x32][0] + 8)
ver = lambda v: "%d.%d.%d" % (v >> 16, v >> 8 & 255, v & 255)
must(plat == 1 and minos <= 26 << 16, "for macOS, 26 or older")
print("platform %d (macOS), least version %s, made for %s" % (plat, ver(minos), ver(sdk)))
must(cstr(cmds[0xE][0] + 12) == "/usr/lib/dyld", "the loader is /usr/lib/dyld")
uuid = b[cmds[0x1B][0] + 8:cmds[0x1B][0] + 24]
must(any(uuid), "a UUID (macOS 26's loader wants one)")
print("uuid", uuid.hex())
print("libraries", *libs)
must("/usr/lib/libSystem.B.dylib" in libs and all(l.startswith("/usr/lib/") for l in libs), "libSystem, and none outside /usr/lib")

last = 0
for name, vm, vs, fo, fs, prot in segs:
    print("segment %-13s at %#x, %#x bytes; file %#x, %#x bytes; %s" % (name, vm, vs, fo, fs, "".join(c for i, c in enumerate("rwx") if prot >> i & 1) or "-"))
    must(vm % 16384 == 0 and fo % 16384 == 0, name + " begins on a page of 16 KiB")
    must(fo + fs <= len(b) and prot & 6 != 6, name + " lies in the file, never both writable and executable")
    must(vm >= last, name + " overlaps no other")
    last = vm + vs
text = [s for s in segs if s[0] == "__TEXT"][0]
link = [s for s in segs if s[0] == "__LINKEDIT"][0]
must(text[3] == 0 and link is segs[-1] and link[3] + link[4] == len(b), "__TEXT first, __LINKEDIT to the file's end")
entry, stack = le("2Q", cmds[0x80000028][0] + 8)
code = [s for s in sects if s[0] == "__text"][0]
must(code[1] <= text[1] + entry < code[1] + code[2], "the entry lies in __text")
print("entry %#x, stack %d" % (text[1] + entry, stack))


def off(va):
    for _, vm, _, fo, fs, _ in segs:
        if vm <= va < vm + fs:
            return va - vm + fo
    raise SystemExit("FAIL: the address %#x is not in the file" % va)


def leb(at):
    v = s = 0
    while True:
        c = b[at]
        v |= (c & 127) << s
        s, at = s + 7, at + 1
        if c < 128:
            return v, at


# dyld's bindings: (address) -> (symbol, library)
binds = {}
rb, rbn, bi, bin_, wb, wbn, lz, lzn, ex, exn = le("10I", cmds[0x80000022][0] + 8)
for start, n in ((bi, bin_), (lz, lzn)):
    at, sym, lib, addr = start, None, 0, 0
    while at < start + n:
        op, im = b[at] & 0xF0, b[at] & 15
        at += 1
        if op == 0x10: lib = im
        elif op == 0x20: lib, at = leb(at)
        elif op == 0x40: sym = cstr(at); at = b.index(0, at) + 1
        elif op == 0x50: must(im == 1, "a binding is a pointer")
        elif op == 0x60: at += next(k for k in range(10) if b[at + k] < 128) + 1
        elif op == 0x70: d, at = leb(at); addr = segs[im][1] + d
        elif op == 0x80: d, at = leb(at); addr = addr + d & 2 ** 64 - 1
        elif op == 0x90: binds[addr] = (sym, libs[lib - 1]); addr += 8
        elif op != 0: must(False, "a binding's code %#x" % op)
must(wbn == 0, "no weak binding")

# the symbols (Go's linker leaves the library's number out of an import's; dyld goes by the bindings)
symoff, nsyms, stroff, strsize = le("4I", cmds[0x2][0] + 8)
imports, syms = set(), {}
for k in range(nsyms):
    sx, ty, se, de, va = le("IBBHQ", symoff + 16 * k)
    name = cstr(stroff + sx)
    if ty & 0xE == 0 and ty & 1:
        imports.add(name)
    elif not ty & 0xE0:
        syms[name] = va
bound = dict(binds.values())
must(set(bound) == imports and set(bound.values()) == {"/usr/lib/libSystem.B.dylib"}, "each import is bound, from libSystem")
print("%d imports, all from libSystem:" % len(bound), *(n[1:] for n in sorted(bound)))

# the way of a call: the variable, the jump, the linker's stub, the place that dyld fills
rebased = set()
at, addr = rb, 0
while at < rb + rbn:
    op, im = b[at] & 0xF0, b[at] & 15
    at += 1
    if op == 0x20: d, at = leb(at); addr = segs[im][1] + d
    elif op == 0x30: d, at = leb(at); addr += d
    elif op == 0x40: addr += 8 * im
    elif op in (0x50, 0x60, 0x70, 0x80):
        n, skip = im, 0
        if op in (0x60, 0x80): n, at = leb(at)
        if op in (0x70,): n, (skip, at) = 1, leb(at)
        if op == 0x80: skip, at = leb(at)
        for _ in range(n):
            rebased.add(addr)
            addr += 8 + skip
    elif op not in (0, 0x10): must(False, "a rebasing's code %#x" % op)
for f in ("dlopen", "dlsym", "dlerror"):
    var = syms["_main.%sAddr" % f]
    must(var in rebased, "main.%sAddr moves with the program" % f)
    pc = le("Q", off(var))[0]
    way = [pc]
    w = le("I", off(pc))[0]
    must(w >> 26 == 5, f + ": a jump")
    pc += ((w & 0x3FFFFFF) ^ 0x2000000) - 0x2000000 << 2
    way.append(pc)
    a, l, j = le("3I", off(pc))
    must(a & 0x9F00001F == 0x90000010 and l & 0xFFC003FF == 0xF9400211 and j == 0xD61F0220, f + ": adrp x16, ldr x17, br x17")
    d = ((a >> 5 & 0x7FFFF) << 2 | a >> 29 & 3)
    d = (d ^ 0x100000) - 0x100000
    slot = (pc & ~4095) + (d << 12) + (l >> 10 & 4095) * 8
    print("%s: %s, %#x: %s" % (f, " ".join(map(hex, way)), slot, binds.get(slot)))
    must(binds.get(slot) == ("_" + f, "/usr/lib/libSystem.B.dylib"), f + " ends at libSystem's " + f)

# the signature
so, ss = le("2I", cmds[0x1D][0] + 8)
must(so + ss == len(b) and so % 16 == 0, "the signature is the file's end")
sig = b[so:]
be = lambda f, d, at=0: struct.unpack_from(">" + f, d, at)
m, n, k = be("3I", sig)
must(m == 0xFADE0CC0 and n <= ss, "the signature's head")
blobs, seen = {}, 12 + 8 * k
for i in range(k):
    slot, o = be("2I", sig, 12 + 8 * i)
    mg, ln = be("2I", sig, o)
    must(o == seen, "the signature's parts follow each other")
    seen = o + ln
    blobs[slot] = (mg, sig[o:o + ln])
must(seen == n, "the signature's length")
must({s: m for s, (m, _) in blobs.items()} == {0: 0xFADE0C02, 2: 0xFADE0C01, 5: 0xFADE7171, 7: 0xFADE7172, 0x10000: 0xFADE0B01}, "the signature's five parts")
if bad:
    raise SystemExit(1)
d = blobs[0][1]
_, dl, dv, df, ho, io, nsp, nco, lim = be("9I", d)
hs, ht, pf, pg = d[36:40]
_, scatter, team, _ = be("4I", d, 40)
lim64, eb, el, ef = be("4Q", d, 56)
ident = d[io:d.index(0, io)].decode()
print("signature: version %#x, flags %#x, identifier %s, %d special and %d code slots, cdhash %s" % (dv, df, ident, nsp, nco, hashlib.sha256(d).hexdigest()[:40]))
must((dv, df, hs, ht, pf, pg, scatter, team, lim64) == (0x20400, 2, 32, 2, 0, 12, 0, 0, 0), "the code directory's fields")
must(lim == so and nco == (so + 4095) // 4096 and ho + 32 * nco == dl and io + len(ident) + 1 == ho - 32 * nsp, "the code directory's sizes")
must((eb, el, ef) == (text[3], text[4], 1), "the code directory's words on __TEXT")
for i in range(nco):
    if hashlib.sha256(b[4096 * i:min(4096 * (i + 1), so)]).digest() != d[ho + 32 * i:ho + 32 * i + 32]:
        must(False, "the hash of page %d" % i)
for s in range(1, nsp + 1):
    want = hashlib.sha256(blobs[s][1]).digest() if s in blobs else bytes(32)
    must(d[ho - 32 * s:ho - 32 * s + 32] == want, "the hash of the special slot %d" % s)
must(nsp == 7 and blobs[2][1][8:] == bytes(4) and blobs[0x10000][1][8:] == b"", "no requirements, no certificate")


def der(d):
    out = []
    while d:
        t, n, h = d[0], d[1], 2
        if n > 127:
            h = 2 + (n & 127)
            n = int.from_bytes(d[2:h], "big")
            must(n > 127, "DER's shortest length")
        must(h + n <= len(d), "DER's length")
        v, d = d[h:h + n], d[h + n:]
        out.append((t, der(v) if t & 0x20 else v))
    return out


xml = blobs[5][1][8:]
ent = plistlib.loads(xml)
must(xml == plist, "the signed entitlements are entitlements.plist's bytes")
tree = der(blobs[7][1][8:])
want = [(0x70, [(2, b"\1"), (0xB0, [(0x30, [(0xC, n.encode()), (1, b"\xff")]) for n in sorted(ent)])])]
must(tree == want and all(v is True for v in ent.values()), "DER says the same as the property list")
must(ent == {"com.apple.security.hypervisor": True}, "the one entitlement")
print("entitlements", ent)
strange = sorted(set(re.findall(rb"/(?:Users|home|root)/[\w./-]+", b)))
must(not strange, "no path of the machine it was built on: %s" % strange[:3])
print("%s: %s" % (path.split("/")[-1], "%d faults" % len(bad) if bad else "as it must be"))
raise SystemExit(1 if bad else 0)

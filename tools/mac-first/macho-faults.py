# macho-faults.py READER PROGRAM PLIST DIR: bytes of the program changed, one place at a time; the reader must refuse each.
import subprocess, sys

reader, program, plist, work = sys.argv[1:]
b = open(program, "rb").read()


def put(at, new): return b[:at] + new + b[at + len(new):]
def of(what, n=0): return b.rindex(what) + n


sig = of(b"\xfa\xde\x0c\xc0")
faults = {
    "a byte of the code": put(0x100000, bytes([b[0x100000] ^ 1])),
    "the last page": put(sig - 1, bytes([b[sig - 1] ^ 1])),
    "the least version 27": put(b.index(bytes.fromhex("320000001800000001000000")) + 12, b"\0\0\x1b\0"),
    "no UUID": put(b.index(bytes.fromhex("1b00000018000000")) + 8, bytes(16)),
    "another library": b.replace(b"/usr/lib/libSystem.B.dylib", b"/opt/lib/libSystem.B.dylib", 1),
    "dlsym by another name": put(b.index(b"_dlsym\0"), b"_dlsyn\0"),
    "the entitlement's name": put(of(b"<key>com.apple.security.hyp", 5), b"cam"),
    "the entitlement in DER": put(of(b"\xfa\xde\x71\x72", 17), b"\x0d"),
    "false in DER": put(of(b"\x01\x01\xff", 2), b"\0"),
    "linker-signed": put(of(b"\xfa\xde\x0c\x02", 12), b"\0\2\0\2"),
    "cut short": b[:-1],
}
for n, c in faults.items():
    p = work + "/program"
    open(p, "wb").write(c)
    r = subprocess.run([sys.executable, "-I", reader, p, plist], capture_output=True, text=True)
    if c == b or r.returncode == 0:
        raise SystemExit("not refused: " + n)
print("mac-first: %d faults in the Mach-O, each refused" % len(faults))

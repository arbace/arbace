# crt-pin-1225: the bytes a C library reads and writes of Python's are Python's own. A buffer mapped beside a mapping of malloc's became
# the C world's in silence: a bytearray under a ctypes object did not see C's writes, and bz2 answered zeros now and then.
import bz2, ctypes, lzma, zlib

TEXT = b"".join(b"root:x:%d:0:root:/root:/bin/bash\n" % i for i in range(60))

for m in (bz2, lzma, zlib):
    bad = []
    for i in range(24):
        d = TEXT[:(i * 37) % len(TEXT) + 1]
        if m.decompress(m.compress(d)) != d:
            bad.append((i, len(d)))
    print(m.__name__, "wrong:", bad)

# a ctypes object over a bytearray's memory, beside mappings of C's
keep = []
for n in (1, 4096, 5000, 70000):
    b = bytearray(n)
    keep.append(ctypes.create_string_buffer(200000))
    c = (ctypes.c_char * n).from_buffer(b)
    keep.append(ctypes.create_string_buffer(200000))
    ctypes.memset(ctypes.addressof(c), 120, n)
    seen = b == b"x" * n
    b[0] = 121
    print(n, seen, c[0], [k.raw.strip(b"\0") for k in keep if isinstance(k, ctypes.Array) and k._length_ == 200000] == [b""] * sum(k._length_ == 200000 for k in keep))
    keep.append((b, c)[1])

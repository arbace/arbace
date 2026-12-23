#!/usr/bin/env python3
"""group.py HIDDEN.edn STD-IFACE.edn FILE.ae: the lines of arbace/rust/front/std_hidden.ae made again from rshidden's OUT: the
containers std-iface.edn has, those of one reason and one list of names on one line, and its sha256 in FILE's head (bin/rust-front
compares it with test/rust/front/std-iface.sha256). Exits 1 where FILE changed."""
import collections
import hashlib
import re
import sys

hidden, iface, out = sys.argv[1:]
text = open(iface, 'rb').read()
have = set(re.findall(r'\(si/(?:impl|trait) "([^"]+)"', text.decode()))
groups = collections.OrderedDict()
for l in open(hidden):
    f = re.findall(r'"([^"]*)"', l)
    if f and f[0] in have:
        groups.setdefault((f[1], ' '.join(f[2:])), []).append(f[0])
lines = '\n'.join('   "%s %s @ %s"' % (why, names, ' '.join(cs)) for (why, names), cs in groups.items())
old = open(out).read()
i, j = old.index('  [\n') + 4, old.index('])\n')
new = re.sub(r"(std-iface\.edn's sha256: )[0-9a-f]{64}", r'\g<1>' + hashlib.sha256(text).hexdigest(), old[:i] + lines + old[j:], count=1)
open(out, 'w').write(new)
sys.exit(new != old)

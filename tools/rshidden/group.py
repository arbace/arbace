#!/usr/bin/env python3
"""group.py HIDDEN.edn STD-IFACE.edn FILE.ae: the lines of arbace/rust/front/std_hidden.ae made again from rshidden's OUT (the
containers std-iface.edn has, those of one reason and one list of names on one line), and STD-IFACE.edn's digest. Exits 1 where FILE
changed."""
import collections
import hashlib
import re
import sys

hidden, iface, out = sys.argv[1:]
have = set(re.findall(r'\(si/(?:impl|trait) "([^"]+)"', open(iface).read()))
groups = collections.OrderedDict()
for l in open(hidden):
    f = re.findall(r'"([^"]*)"', l)
    if f and f[0] in have:
        groups.setdefault((f[1], ' '.join(f[2:])), []).append(f[0])
lines = '\n'.join('   "%s %s @ %s"' % (why, names, ' '.join(cs)) for (why, names), cs in groups.items())
old = open(out).read()
i, j = old.index('  [\n') + 4, old.index('])\n')
new = old[:i] + lines + old[j:]
new = re.sub(r'\(def made-from "[^"]*"\)', '(def made-from "%s")' % hashlib.sha256(open(iface, 'rb').read()).hexdigest(), new)
open(out, 'w').write(new)
sys.exit(new != old)

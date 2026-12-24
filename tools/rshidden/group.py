#!/usr/bin/env python3
"""group.py HIDDEN.edn STD-IFACE.edn FILE.ae: the lines of arbace/rust/front/std_hidden.ae made again from rshidden's OUT (the
containers std-iface.edn has and the modules, those of one reason and one list of names on one line), its facts, and STD-IFACE.edn's digest. Exits 1 where FILE
changed."""
import collections
import hashlib
import re
import sys

hidden, iface, out = sys.argv[1:]
have = set(re.findall(r'\(si/(?:impl|trait) "([^"]+)"', open(iface).read()))
groups = collections.OrderedDict()
facts = []
for l in open(hidden):
    f = re.findall(r'"([^"]*)"', l)
    if re.match(r'\((required|open|fields|unsized|needs|tail) ', l):
        facts.append('   "%s"' % ' '.join([l[1:l.index(' ')]] + f))
    elif f and (f[0] in have or l.startswith('(module ')):
        groups.setdefault((f[1], ' '.join(f[2:])), []).append(f[0])
lines = '\n'.join('   "%s %s @ %s"' % (why, names, ' '.join(cs)) for (why, names), cs in groups.items())
old = new = open(out).read()
for name, ls in (('lines', lines), ('facts', '\n'.join(facts))):
    i = new.index('  [\n', new.index('^:private %s' % name)) + 4
    new = new[:i] + ls + new[new.index('])\n', i):]
new = re.sub(r'\(def made-from "[^"]*"\)', '(def made-from "%s")' % hashlib.sha256(open(iface, 'rb').read()).hexdigest(), new)
open(out, 'w').write(new)
sys.exit(new != old)

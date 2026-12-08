#!/usr/bin/env python3
"""JB0 (doc/go/JAVA-BASE-SURVEY.md): the gaps of java.base's exported API in a coverage run.

Reads bin/jrt-coverage's members file ($JRT_COVERAGE_WORK/members.edn: every API class and member
with its status) and prints, as JSON: the classes not in Go (absent or cut) by package, top-level
or member class; and the members not provided (stub, outside-type, cut, absent; partial apart) of
the classes in Go, by class; the members recorded by design (:by-design, JB5: test/jrt/java-base-by-design.edn, a
member's line [:kind "name" "desc" :by-design :its-status-in-Go]) apart, under 'by-design'.

Usage: gaps.py MEMBERS.edn [OUT.json]
"""
import json
import re
import sys
from collections import Counter, defaultdict

PROVIDED = {'translated', 'partial', 'hand-written'}


def parse(path):
    t = open(path).read()
    # ["pkg" [ classes ]] ... ; a class ["name" :status [members]]; a member [:kind "name" "desc" :status], a by-design
    # one's status followed by its status in Go (JB5)
    classes = []
    for m in re.finditer(r'\["([\w.$]+)"\s+:([\w-]+)\s+\[((?:\s*\[:[a-z]+\s+"[^"]*"\s+"[^"]*"\s+:[\w-]+(?:\s+:[\w-]+)?\])*)\s*\]\]', t):
        name, st, body = m.groups()
        mem = re.findall(r'\[:([a-z]+)\s+"([^"]*)"\s+"([^"]*)"\s+:([\w-]+)(?:\s+:[\w-]+)?\]', body)
        classes.append((name, st, mem))
    return classes


def main():
    classes = parse(sys.argv[1])
    out = {'classes': len(classes), 'members': sum(len(m) for _, _, m in classes)}
    notgo = defaultdict(list)
    gaps = {}
    by_status = Counter()
    for name, st, mem in classes:
        pkg = name.rsplit('.', 1)[0] if '$' not in name else name.split('$')[0].rsplit('.', 1)[0]
        for k, n, d, s in mem:
            by_status[s] += 1
        if st in ('absent', 'cut'):
            notgo[pkg].append({'class': name, 'status': st, 'top': '$' not in name, 'members': len(mem)})
        else:
            g = [[k, n, d, s] for k, n, d, s in mem if (s not in PROVIDED or s == 'partial') and s != 'by-design']
            if g:
                gaps[name] = {'status': st, 'members': len(mem), 'gaps': g}
            bd = [[k, n, d] for k, n, d, s in mem if s == 'by-design']
            if bd:
                out.setdefault('by-design', {})[name] = bd
    out['members-by-status'] = dict(by_status)
    out['not-in-go'] = dict(sorted(notgo.items()))
    out['not-in-go-count'] = {'classes': sum(len(v) for v in notgo.values()),
                              'top': sum(1 for v in notgo.values() for c in v if c['top']),
                              'members': sum(c['members'] for v in notgo.values() for c in v)}
    out['member-gaps'] = gaps
    out['member-gaps-count'] = Counter(s for v in gaps.values() for _, _, _, s in v['gaps'])
    s = json.dumps(out, indent=1)
    if len(sys.argv) > 2:
        open(sys.argv[2], 'w').write(s)
    print(json.dumps({k: out[k] for k in ('classes', 'members', 'members-by-status', 'not-in-go-count',
                                          'member-gaps-count')}))
    for p, v in out['not-in-go'].items():
        print(p, len(v), ' '.join(c['class'].rsplit('.', 1)[1] + ('' if c['status'] == 'absent' else '(cut)') for c in v))


if __name__ == '__main__':
    main()

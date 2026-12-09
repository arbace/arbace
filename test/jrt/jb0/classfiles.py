#!/usr/bin/env python3
"""JB0 (doc/go/JAVA-BASE-SURVEY.md): java.base's API and native methods read from its class files.

Reads a module's exploded class files (default jdk26u's build tree, java.base) without a JVM and
writes one JSON object: for every class, its binary name, package, access flags, whether it is an
API class (a public top-level class of an exported package, or a public or protected member class
of an API class, protected only when the outer class is not final; not synthetic, anonymous or
local: test/jrt/jrt_coverage.ae's accessible-class?), and its methods and fields (name,
descriptor, flags). The API members are public, or protected in a non-final class; not synthetic,
not bridges (jrt_coverage.ae's api-member?).

Usage: classfiles.py MODULE-DIR EXPORTS-TXT OUT.json
"""
import json
import os
import struct
import sys

ACC_PUBLIC, ACC_PRIVATE, ACC_PROTECTED, ACC_STATIC, ACC_FINAL = 0x1, 0x2, 0x4, 0x8, 0x10
ACC_BRIDGE, ACC_NATIVE, ACC_INTERFACE, ACC_ABSTRACT, ACC_SYNTHETIC = 0x40, 0x100, 0x200, 0x400, 0x1000
ACC_ANNOTATION, ACC_ENUM = 0x2000, 0x4000


def parse(path):
    with open(path, 'rb') as f:
        b = f.read()
    pos = 8
    (n,) = struct.unpack_from('>H', b, pos)
    pos += 2
    cp = [None] * n
    i = 1
    while i < n:
        tag = b[pos]
        pos += 1
        if tag == 1:
            (ln,) = struct.unpack_from('>H', b, pos)
            pos += 2
            cp[i] = ('utf8', b[pos:pos + ln].decode('utf-8', 'replace'))
            pos += ln
        elif tag in (3, 4):
            pos += 4
        elif tag in (5, 6):
            pos += 8
            i += 1
        elif tag == 7:
            cp[i] = ('class', struct.unpack_from('>H', b, pos)[0])
            pos += 2
        elif tag in (8, 16, 19, 20):
            pos += 2
        elif tag in (9, 10, 11, 12, 17, 18):
            pos += 4
        elif tag == 15:
            pos += 3
        else:
            raise ValueError('%s: constant tag %d' % (path, tag))
        i += 1

    def utf(k):
        return cp[k][1]

    def cls(k):
        return utf(cp[k][1]) if k else None
    acc, this, sup = struct.unpack_from('>HHH', b, pos)
    pos += 6
    (ni,) = struct.unpack_from('>H', b, pos)
    pos += 2 + 2 * ni

    def members(pos):
        (cnt,) = struct.unpack_from('>H', b, pos)
        pos += 2
        out = []
        for _ in range(cnt):
            fl, nm, ds, na = struct.unpack_from('>HHHH', b, pos)
            pos += 8
            for _ in range(na):
                (_, ln) = struct.unpack_from('>HI', b, pos)
                pos += 6 + ln
            out.append({'name': utf(nm), 'desc': utf(ds), 'flags': fl})
        return out, pos
    fields, pos = members(pos)
    methods, pos = members(pos)
    (na,) = struct.unpack_from('>H', b, pos)
    pos += 2
    inner = {}
    for _ in range(na):
        an, ln = struct.unpack_from('>HI', b, pos)
        pos += 6
        if utf(an) == 'InnerClasses':
            (k,) = struct.unpack_from('>H', b, pos)
            q = pos + 2
            for _ in range(k):
                ic, oc, nn, fl = struct.unpack_from('>HHHH', b, q)
                q += 8
                inner[cls(ic)] = {'outer': cls(oc), 'named': nn != 0, 'flags': fl}
        pos += ln
    name = cls(this)
    return {'internal': name, 'flags': acc, 'super': cls(sup), 'fields': fields, 'methods': methods,
            'inner': inner.get(name)}


def main():
    mod, exports_txt, out = sys.argv[1:4]
    exports = set(l.strip() for l in open(exports_txt) if l.strip())
    classes = {}
    for d, _, fs in os.walk(mod):
        for f in fs:
            if f.endswith('.class') and f not in ('module-info.class', 'package-info.class'):
                c = parse(os.path.join(d, f))
                classes[c['internal']] = c
    memo = {}

    def api(n):
        if n in memo:
            return memo[n]
        c = classes.get(n)
        r = False
        if c is not None and not (c['flags'] & ACC_SYNTHETIC):
            pkg = n.rsplit('/', 1)[0].replace('/', '.')
            ic = c['inner']
            if ic is None or ic['outer'] is None and not ic['named']:
                # top level, or anonymous (outer None, no name) / local (outer None, named)
                r = ic is None and pkg in exports and bool(c['flags'] & ACC_PUBLIC)
            elif ic['outer'] is not None and ic['named']:
                o = classes.get(ic['outer'])
                fl = ic['flags']
                r = (o is not None and api(ic['outer'])
                     and (bool(fl & ACC_PUBLIC) or (bool(fl & ACC_PROTECTED) and not o['flags'] & ACC_FINAL)))
        memo[n] = r
        return r
    res = []
    for n in sorted(classes):
        c = classes[n]
        a = api(n)
        final = bool(c['flags'] & ACC_FINAL)

        def am(m, is_method):
            fl = m['flags']
            if fl & ACC_SYNTHETIC or (is_method and fl & ACC_BRIDGE) or m['name'] == '<clinit>':
                return False
            return bool(fl & ACC_PUBLIC) or (bool(fl & ACC_PROTECTED) and not final)
        res.append({
            'name': n.replace('/', '.'), 'internal': n, 'package': n.rsplit('/', 1)[0].replace('/', '.'),
            'exported': n.rsplit('/', 1)[0].replace('/', '.') in exports,
            'api': a, 'top': c['inner'] is None, 'flags': c['flags'], 'super': c['super'],
            'methods': [dict(m, api=a and am(m, True)) for m in c['methods']],
            'fields': [dict(f, api=a and am(f, False)) for f in c['fields']],
        })
    with open(out, 'w') as f:
        json.dump(res, f)
    print('%d classes, %d API classes (%d top-level), %d native methods'
          % (len(res), sum(1 for c in res if c['api']), sum(1 for c in res if c['api'] and c['top']),
             sum(1 for c in res for m in c['methods'] if m['flags'] & ACC_NATIVE)))


if __name__ == '__main__':
    main()

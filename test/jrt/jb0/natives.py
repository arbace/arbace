#!/usr/bin/env python3
"""JB0 (doc/go/JAVA-BASE-SURVEY.md): java.base's native methods against jrt.

For every native method of java.base's class files (classfiles.py's output), how the Go build
provides it:

  hand-written   its class is one of jrt's hand-written classes (go/arbace/jrt: the manifest or a
                 Define registration): jrt's Go is the class, the native has no meaning of its own
                 (provided when the manifest lists the member, else counted apart as hand-written-absent)
  jrt-native     its class has Java forms (jdk/forms, jrt's own Java included) where the method is
                 still native, and jrt defines its function C_M..._native (J2G-SPEC §9.1)
  jrt-method     the same, but jrt defines the method's own Go function (C_M...), which j2g then
                 leaves to jrt (J2G-SPEC §9.1, "Members the program's support code provides")
  java-body      its class has Java forms where the method is not native (jrt's own Java, overlay/jdk/java.base,
                 or a variant, overlay/jdk/variants, gives it a body)
  variant-cut    a variant cuts it (j2g/cut)
  not-in-forms   its class has forms that lack the method (jrt's own Java replaced the class: a
                 subset, or the native moved to a jdk.internal.jrt Host* class's native)
  missing        native in the forms, no jrt function: a call is not translated (reached: the Go would
                 not build; j2g's program leaves it a stub when nothing reaches it)
  class-absent   its class is in no world (neither forms nor jrt)

The forms are read as text: each (defclass NAME ...) by its indentation, each (method ... NAME
[...]) with its flags; methods are matched by class, name and arity.

Usage: natives.py ROOT CLASSFILES.json J2G-OUT OUT.json
  J2G-OUT: j2g's output for the program (report.edn, prog/): a missing native's reach (a stub, or
  translated) is read from it.
"""
import json
import os
import re
import sys

ACC_NATIVE = 0x100


def strip_meta(s):
    """The tokens of a form's head with ^{...} and ^:k / ^Tag metadata removed."""
    out, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if c.isspace():
            i += 1
        elif s.startswith('^{', i):
            d, i = 0, i + 1
            while i < n:
                if s[i] == '{':
                    d += 1
                elif s[i] == '}':
                    d -= 1
                    if d == 0:
                        i += 1
                        break
                i += 1
        elif c == '^':
            j = i + 1
            if j < n and s[j] == '(':
                d = 0
                while j < n:
                    if s[j] == '(':
                        d += 1
                    elif s[j] == ')':
                        d -= 1
                        if d == 0:
                            j += 1
                            break
                    j += 1
            else:
                while j < n and not s[j].isspace() and s[j] not in '[]()':
                    j += 1
            i = j
        elif c == '[':
            out.append('[')
            i += 1
            break
        elif c in '()]':
            out.append(c)
            i += 1
            break
        else:
            j = i
            while j < n and not s[j].isspace() and s[j] not in '[]()':
                j += 1
            out.append(s[i:j])
            i = j
    return out, s[i:]


def arity(rest, static):
    """The parameters of a method's vector (the text after its '['), less this."""
    d, toks, cur, i = 1, [], '', 0
    while i < len(rest) and d > 0:
        c = rest[i]
        if c == '[':
            d += 1
        elif c == ']':
            d -= 1
            if d == 0:
                break
        i += 1
    v = rest[:i]
    v = re.sub(r'\^\{[^}]*\}', ' ', v)
    v = re.sub(r'\^\([^)]*\)', ' ', v)
    v = re.sub(r'\^\S+', ' ', v)
    ps = [t for t in v.split() if t]
    if not static and ps and ps[0] == 'this':
        ps = ps[1:]
    return len(ps)


def scan_forms(path, pkg, variant=False):
    """{(internal, name, arity): kind} for a forms file: kind 'native' or 'body' (a method), 'cut' (a
    variant's j2g/cut)."""
    res = {}
    stack = []
    for line in open(path, encoding='utf-8', errors='replace'):
        ind = len(line) - len(line.lstrip(' '))
        s = line.strip()
        m = re.match(r'\((defclass|j2g/variant)\s+(.*)', s)
        if m:
            toks, _ = strip_meta(m.group(2))
            if toks:
                while stack and stack[-1][0] >= ind:
                    stack.pop()
                name = toks[0]
                if m.group(1) == 'j2g/variant' and '$' in name:
                    stack.append((ind, name.replace('.', '$')))
                else:
                    stack.append((ind, name))
            continue
        m = re.match(r'\((method|j2g/cut)\s+(.*)', s)
        if m and stack:
            head = m.group(2)
            toks, rest = strip_meta(head)
            if not toks or toks[0] in ('[', '(') or toks[0].startswith('('):
                continue
            while stack and stack[-1][0] >= ind:
                stack.pop()
            if not stack:
                continue
            cls = '$'.join(n for _, n in stack) if not stack[0][1].count('$') else stack[0][1] + ''.join('$' + n for _, n in stack[1:])
            internal = pkg.replace('.', '/') + '/' + cls
            static = '^:static' in head.split('[')[0]
            name = toks[0]
            if name == 'static-initializer':
                continue
            if '[' not in toks:
                continue
            a = arity(rest, static)
            if m.group(1) == 'j2g/cut':
                kind = 'cut'
            else:
                kind = 'native' if '^:native' in head.split('[')[0] else 'body'
            res[(internal, name, a)] = kind
    return res


def desc_arity(d):
    ps = d[1:d.index(')')]
    n, i = 0, 0
    while i < len(ps):
        while ps[i] == '[':
            i += 1
        if ps[i] == 'L':
            i = ps.index(';', i)
        i += 1
        n += 1
    return n


def go_class_name(internal):
    return internal.rsplit('/', 1)[1].replace('$', '_')


def main():
    root, cf, j2g, out = sys.argv[1:5]
    classes = json.load(open(cf))
    # the forms: jdk/forms (the converted jdk26u files and jrt's own Java), then the variants
    forms = {}
    form_classes = set()
    for d, _, fs in os.walk(os.path.join(root, 'jdk/forms')):
        for f in fs:
            if f.endswith('.ae'):
                rel = os.path.relpath(os.path.join(d, f), os.path.join(root, 'jdk/forms'))
                pkg = os.path.dirname(rel).replace('/', '.')
                r = scan_forms(os.path.join(d, f), pkg)
                forms.update(r)
                form_classes.add(rel[:-3])
                form_classes.update(k[0] for k in r)
    variants = {}
    vdir = os.path.join(root, 'overlay/jdk/variants')
    for f in sorted(os.listdir(vdir)):
        if f.endswith('.ae'):
            p = os.path.join(vdir, f)
            txt = open(p, encoding='utf-8', errors='replace').read()
            m = re.search(r"\(in-ns '([\w.]+)\)", txt)
            if m:
                variants.update(scan_forms(p, m.group(1), True))
    # jrt's hand-written classes and natives
    jrt = os.path.join(root, 'go/arbace/jrt')
    funcs = set()
    allfuncs = set()
    hw = set()
    for d, _, fs in os.walk(jrt):
        for f in fs:
            if f.endswith('.ae'):
                t = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
                funcs.update(re.findall(r'\(go/func\s+([A-Za-z0-9_]+_native)\b', t))
                allfuncs.update(re.findall(r'\(go/func\s+([A-Za-z0-9_]+)\b', t))
                hw.update(n.replace('.', '/') for n in re.findall(r'\(Define\s+\(addr\s+\(lit\s+ClassInfo\s+:Name\s+"([\w.$]+)"', t))
    man = open(os.path.join(jrt, 'manifest.edn')).read()
    # the manifest's members, by class: [:method "name" "desc" ...] after each class's key
    man_members = {}
    for blk in re.split(r'\n (?=\{?[a-z]+(?:\.[\w$]+)+\n)', man):
        mm = re.match(r'\{?([a-z]+(?:\.[\w$]+)+)\n', blk)
        if mm:
            man_members[mm.group(1).replace('.', '/')] = set(
                re.findall(r'\[:(?:method|ctor)\s+"([^"]*)"\s+"([^"]*)"', blk))
    hw.update(n.replace('.', '/') for n in re.findall(r'^\s?\{?([a-z]+(?:\.[\w$]+)+)$', man, re.M))
    # what the program translated: its stubs (J2g_NotTranslated "C.m(desc)")
    stubs = set()
    pj = os.path.join(j2g, 'prog/go/arbace/jrt')
    for f in os.listdir(pj) if os.path.isdir(pj) else []:
        if f.endswith('.ae'):
            t = open(os.path.join(pj, f), encoding='utf-8', errors='replace').read()
            for s in re.findall(r'J2g_NotTranslated "([^"]+)"', t):
                s = s.split(': ')[0]
                i = s.find('(')
                j = s.rfind('.', 0, i)
                stubs.add((s[:j].replace('.', '/'), s[j + 1:i], s[i:]))
    rows = []
    for c in classes:
        for m in c['methods']:
            if not m['flags'] & ACC_NATIVE:
                continue
            n, name, desc = c['internal'], m['name'], m['desc']
            a = desc_arity(desc)
            k = (n, name, a)
            g = go_class_name(n)
            impl = any(f.startswith(g + '_') and f.lower().startswith((g + '_' + name).lower() + '_')
                       or f.lower().startswith((g + '_' + name).lower() + '_') for f in funcs)
            if k in variants and variants[k] in ('cut', 'body'):
                st = 'variant-cut' if variants[k] == 'cut' else 'java-body'
            elif n in hw and n not in form_classes:
                st = 'hand-written'
            elif k in forms:
                if forms[k] == 'native':
                    pre = g + '_' + name[:1].upper() + name[1:] + '_'
                    st = ('jrt-native' if impl else
                          'jrt-method' if any(f.startswith(pre) and not f.endswith('_native') for f in allfuncs)
                          else 'missing')
                else:
                    st = 'java-body'
            elif n in form_classes or n.split('$')[0] in form_classes:
                st = 'not-in-forms'
            elif n in hw or n.split('$')[0] in hw:
                st = 'hand-written'
            else:
                st = 'class-absent'
            reach = None
            if st == 'hand-written':
                reach = 'in-manifest' if (name, desc) in man_members.get(n, set()) else 'jrt-internal'
            if st == 'missing':
                reach = 'stub' if (n, name, desc) in stubs else 'not-stubbed'
            rows.append({'class': n.replace('/', '.'), 'package': c['package'], 'exported': c['exported'],
                         'api': c['api'], 'name': name, 'desc': desc, 'status': st, 'reach': reach})
    json.dump(rows, open(out, 'w'), indent=0)
    from collections import Counter
    print('natives:', len(rows), dict(Counter(r['status'] for r in rows)))
    print('missing reach:', dict(Counter(r['reach'] for r in rows if r['status'] == 'missing')))
    print('hand-written:', dict(Counter(r['reach'] for r in rows if r['status'] == 'hand-written')))
    print('API natives:', sum(1 for r in rows if r['api']), dict(Counter(r['status'] for r in rows if r['api'])))


if __name__ == '__main__':
    main()

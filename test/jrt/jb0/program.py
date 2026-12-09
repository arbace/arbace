#!/usr/bin/env python3
"""JB0 (doc/go/JAVA-BASE-SURVEY.md): the whole-java.base program.

Writes a user's program (doc/go/BUILD.md, "A user's program") whose roots are java.base's exported
API: a Java forms class jb0.Main whose main prints a line, and a native-image reflect-config.json
(J2G-SPEC §4.1, "Roots from a program's metadata") with one entry for every API class of
classfiles.py's output: its initializer, every public method and constructor (allPublicMethods,
allPublicConstructors), and by name every protected method (j2g's root-keys roots a named method
whatever its access), its API fields registered by name. j2g's report then lists the
classes no world holds (:metadata's :roots-absent) and translates every member it holds (the
protected ones included, which the shipped build leaves as stubs).

Usage: program.py CLASSFILES.json DIR
"""
import json
import os
import sys

ACC_PUBLIC, ACC_PROTECTED = 0x1, 0x4


def main():
    cf, d = sys.argv[1:3]
    classes = json.load(open(cf))
    os.makedirs(os.path.join(d, 'java', 'jb0'), exist_ok=True)
    meta = os.path.join(d, 'resources', 'api', 'META-INF', 'native-image', 'jb0')
    os.makedirs(meta, exist_ok=True)
    with open(os.path.join(d, 'program.edn'), 'w') as f:
        f.write(';; JB0: the whole-java.base program (test/jrt/jb0/program.py; doc/go/JAVA-BASE-SURVEY.md).\n'
                '{:main-class jb0.Main :name "jb0"}\n')
    with open(os.path.join(d, 'java', 'jb0.ae'), 'w') as f:
        f.write('(ns jb0)\n\n(load "jb0/Main")\n')
    with open(os.path.join(d, 'java', 'jb0', 'Main.ae'), 'w') as f:
        f.write("(in-ns 'jb0)\n\n(defclass ^:public Main\n"
                "  (method ^:public ^:static main ^void [^String/1 args]\n"
                "    (.println System/out \"jb0: java.base's exported API\")))\n")
    entries = []
    for c in classes:
        if not c['api']:
            continue
        prot = sorted({m['name'] for m in c['methods']
                       if m['api'] and m['flags'] & ACC_PROTECTED and m['name'] != '<init>'})
        e = {'name': c['name'], 'allPublicMethods': True, 'allPublicConstructors': True,
             }
        fs = sorted({x['name'] for x in c['fields'] if x['api']})
        if fs:
            e['fields'] = [{'name': n} for n in fs]
        if any(m['api'] and m['flags'] & ACC_PROTECTED and m['name'] == '<init>' for m in c['methods']):
            e['allDeclaredConstructors'] = True
        if prot:
            e['methods'] = [{'name': n} for n in prot]
        entries.append(e)
    with open(os.path.join(meta, 'reflect-config.json'), 'w') as f:
        json.dump(entries, f, indent=1)
    print('%d classes rooted' % len(entries))


if __name__ == '__main__':
    main()

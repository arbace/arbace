#!/usr/bin/env python3
"""JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): classfiles.py's API as the data jrt.jrt-coverage measures.

test/jrt/jrt_coverage.ae reads java.base's API by reflection on the running JDK 26 (bin/jrt-coverage on the frozen
JVM). This writes the same API from classfiles.py's output (java.base's class files read without a JVM, JB0) in the
shape of jrt.jrt-coverage/api, so that bin/jrt-coverage --api FILE measures on the tools' host, no JVM:

  {:jdk "VERSION"
   :api {"PACKAGE" [{:name "a.b.C" :internal "a/b/C" :kind :class
                     :members [[:method "name" "(desc)R" abstract?] ...]   ; jrt_coverage.ae's api-members
                     :statics [[:method "name" "(desc)R"] [:field "name" "desc"] ...]} ...]}}

Classes: the API classes (classfiles.py's 'api'), by package, in the order of their binary names (as
package-class-names lists the image's class files). Members: the API members ('api'), methods but <clinit> and
constructors and fields, each [kind name desc abstract?] (a field's desc its type, abstract false for constructors
and fields); :statics the static ones among them (jrt_coverage.ae's measure asks reflection for them).

Usage: api_edn.py CLASSFILES.json JDK-VERSION OUT.edn
"""
import json
import sys

ACC_STATIC, ACC_INTERFACE, ACC_ABSTRACT, ACC_ANNOTATION, ACC_ENUM = 0x8, 0x200, 0x400, 0x2000, 0x4000


def s(x):
    return '"' + x.replace('\\', '\\\\').replace('"', '\\"') + '"'


def kind(c):
    f = c['flags']
    if f & ACC_ANNOTATION:
        return ':annotation'
    if f & ACC_INTERFACE:
        return ':interface'
    if f & ACC_ENUM and c['super'] == 'java/lang/Enum':
        return ':enum'
    if c['super'] == 'java/lang/Record':
        return ':record'
    return ':class'


KORD = {'ctor': 0, 'field': 1, 'method': 2}


def main():
    cf, jdk, out = sys.argv[1:4]
    classes = json.load(open(cf))
    pk = {}
    for c in sorted(classes, key=lambda c: c['name']):
        if c['api']:
            pk.setdefault(c['package'], []).append(c)
    lines = ['{:jdk ' + s(jdk), ' :api', ' {']
    n = m = 0
    for p in sorted(pk):
        lines.append('  ' + s(p))
        lines.append('  [')
        for c in pk[p]:
            mem, st = [], []
            for x in c['methods']:
                if not x['api'] or x['name'] == '<clinit>':
                    continue
                k = 'ctor' if x['name'] == '<init>' else 'method'
                mem.append((k, x['name'], x['desc'], k == 'method' and bool(x['flags'] & ACC_ABSTRACT)))
                if x['flags'] & ACC_STATIC:
                    st.append((k, x['name'], x['desc']))
            for x in c['fields']:
                if not x['api']:
                    continue
                mem.append(('field', x['name'], x['desc'], False))
                if x['flags'] & ACC_STATIC:
                    st.append(('field', x['name'], x['desc']))
            # jrt_coverage.ae's api-members sorts its vectors: by kind's name, then name, desc, abstract?
            mem.sort(key=lambda t: (KORD[t[0]], t[1], t[2], t[3]))
            n += 1
            m += len(mem)
            lines.append('   {:name %s :internal %s :kind %s' % (s(c['name']), s(c['internal']), kind(c)))
            lines.append('    :members [' + ' '.join('[:%s %s %s %s]' % (k, s(a), s(d), 'true' if ab else 'false')
                                                  for k, a, d, ab in mem) + ']')
            lines.append('    :statics [' + ' '.join('[:%s %s %s]' % (k, s(a), s(d)) for k, a, d in st) + ']}')
        lines.append('  ]')
    lines.append(' }}')
    open(out, 'w').write('\n'.join(lines) + '\n')
    print('%d packages, %d API classes, %d API members' % (len(pk), n, m))


if __name__ == '__main__':
    main()

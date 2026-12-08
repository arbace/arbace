"""By hand only (an oracle, never a check's verdict; doc/mlir/LINALG-YAML.md, "The evidence"): llvm-tblgen's records of
LinalgStructuredOps.td, read with the port's LinalgNamedStructuredOps.yamlgen.td on its include path (`--dump-json`),
against what the Python OpDSL's own definitions (mlir/python/mlir/dialects/linalg/opdsl/ops/core_named_ops.py at the pin,
read by Python's ast, not by YAML) say each named op must be: its C++ class (dsl.py's rule or op_class_name), its mnemonic
(the function's name or op_name), the dialect's cppNamespace, the arguments (inputs, outputs, then each attribute
definition in order: a function attribute with its default, an index attribute with its rank and default indices), the
interfaces among the traits (implements), hasCanonicalizer (defines), and the summary and description (the docstring as
inspect.getdoc gives it, split as the generator splits it).

python3 -I test/mlir/linalg_yaml_oracle.py DUMP.json core_named_ops.py  -> a line per difference, then a summary; exit 1
on any difference."""
import ast
import json
import sys

# Upstream's own drift at the pin, not the port's: core_named_ops.py's fill docstring was reworded after
# LinalgNamedStructuredOps.yaml was last generated (the YAML, the build's input, keeps the old text).
KNOWN = {('FillOp', 'description')}


def main(dump_path, py_path):
    j = json.load(open(dump_path))
    tree = ast.parse(open(py_path).read())
    expected = []
    for f in tree.body:
        if not isinstance(f, ast.FunctionDef):
            continue
        dec = [d for d in f.decorator_list
               if (isinstance(d, ast.Name) and d.id == 'linalg_structured_op')
               or (isinstance(d, ast.Call) and getattr(d.func, 'id', None) == 'linalg_structured_op')]
        if not dec:
            continue
        kw = {k.arg: k.value.value for d in dec if isinstance(d, ast.Call) for k in d.keywords}
        op_name = kw.get('op_name', f.name)
        cls = kw.get('op_class_name', ''.join(x.title() for x in op_name.split('_')) + 'Op')
        attrs = []
        for a, dflt in zip(f.args.args[len(f.args.args) - len(f.args.defaults):], f.args.defaults):
            if not isinstance(dflt, ast.Call):
                continue
            fn = dflt.func.id
            dkw = {k.arg: k.value for k in dflt.keywords}
            if fn in ('UnaryFnAttrDef', 'BinaryFnAttrDef', 'TernaryFnAttrDef', 'TypeFnAttrDef'):
                enum = fn[:-len('AttrDef')]
                attrs.append((a.arg, 'fn', enum + 'Attr', '%s::%s' % (enum, dkw['default'].attr)))
            elif fn == 'IndexAttrDef':
                vals = [e.value for e in dkw['default'].elts]
                assert len(vals) == len(dflt.args)
                attrs.append((a.arg, 'index', len(dflt.args),
                              '{ ' + ', '.join('static_cast<int64_t>(%d)' % v for v in vals) + ' }'))
        interfaces, defines = [], []
        for st in f.body:
            if isinstance(st, ast.Expr) and isinstance(st.value, ast.Call) and getattr(st.value.func, 'id', None) in ('implements', 'defines'):
                names = [x.id for x in st.value.args]
                if st.value.func.id == 'implements':
                    interfaces += ['Linalg' + n for n in names]
                else:
                    defines += ['has' + n for n in names]
        doc = ast.get_docstring(f, clean=True) or ''
        summary, _, description = doc.strip().partition('\n\n')
        expected.append(dict(cls=cls, op_name=op_name, attrs=attrs, interfaces=interfaces, defines=defines,
                             summary=summary.strip(), description=description.strip()))

    diffs, known = [], []
    got = [k for k in j['!instanceof']['Op'] if any('yamlgen' in l for l in j[k].get('!locs', []))]
    if sorted(got) != sorted(e['cls'] for e in expected):
        diffs.append('the defs: tblgen %s, OpDSL %s' % (sorted(got), sorted(e['cls'] for e in expected)))
    for e in expected:
        d = j.get(e['cls'])
        if d is None:
            diffs.append('%s: no record' % e['cls'])
            continue
        def check(what, a, b):
            if a != b and (e['cls'], what) in KNOWN:
                known.append('%s: %s (known upstream drift)' % (e['cls'], what))
            elif a != b:
                diffs.append('%s: %s: tblgen %r, OpDSL %r' % (e['cls'], what, a, b))
        check('opName', d['opName'], e['op_name'])
        check('dialect', d['opDialect']['def'], 'Linalg_Dialect')
        check('cppNamespace', d['cppNamespace'], '::mlir::linalg')
        check('dialect cppNamespace', j['Linalg_Dialect']['cppNamespace'], '::mlir::linalg')
        args = d['arguments']['args']
        check('argument names', [n for _, n in args], ['inputs', 'outputs'] + [a[0] for a in e['attrs']])
        check('inputs', j[args[0][0]['def']]['!superclasses'][-1], 'Variadic')
        check('outputs', j[args[1][0]['def']]['!superclasses'][-1], 'Variadic')
        for (rec, name), a in zip(args[2:], e['attrs']):
            r = j[rec['def']]
            check(name + ' class', r['!superclasses'][-1], 'DefaultValuedOptionalAttr')
            check(name + ' default', r['defaultValue'], a[3])
            base = r['baseAttr']['def']
            if a[1] == 'fn':
                check(name + ' base', base, a[2])
            else:
                b = j[base]
                check(name + ' base', b['!superclasses'][-1], 'RankedI64ElementsAttr')
                check(name + ' rank', b['summary'], '64-bit signless int elements attribute of shape [%d]' % a[2])
        traits = [t['def'] for t in d['traits']]
        for i in ['LinalgContractionOpInterface', 'LinalgConvolutionOpInterface', 'LinalgFillOpInterface']:
            check('trait ' + i, i in traits, i in e['interfaces'])
        check('AttrSizedOperandSegments', 'AttrSizedOperandSegments' in traits, True)
        check('hasCanonicalizer', d['hasCanonicalizer'], 1 if 'hasCanonicalizer' in e['defines'] else 0)
        check('hasFolder', d['hasFolder'], 1)
        check('hasCustomAssemblyFormat', d['hasCustomAssemblyFormat'], 1)
        check('summary', d['summary'], e['summary'])
        check('description', d['description'], e['description'])
        check('results', d['results']['printable'].split(':$')[-1].rstrip(')'), 'result_tensors')
        check('regions', d['regions']['printable'].split(':$')[-1].rstrip(')'), 'region')
    for x in diffs + known:
        print(x)
    n_attrs = sum(len(e['attrs']) for e in expected)
    print('oracle: %d ops in the tblgen records, %d in the OpDSL, %d attributes, %d differences, %d known'
          % (len(got), len(expected), n_attrs, len(diffs), len(known)))
    return 1 if diffs else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1], sys.argv[2]))

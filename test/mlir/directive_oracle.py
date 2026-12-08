# bin/repr-mlir ods directive's oracle (doc/mlir/ODS.md), by hand only: DirectiveCommonGen.cpp's emitDecls written again
# in Python over llvm-tblgen's --dump-json of OMP.td / ACC.td, its text compared with arbace.mlir.directive's.
#   directive_oracle.py JSON DIALECT GENERATED.td      prints `equal` or the first differing line
import json, sys

def natural_key(name):
    import re
    return [(0, int(t)) if t.isdigit() else (1, t) for t in re.findall(r"\d+|\D+", name)]

def spelling_for_identifier(db, rec):
    best, best_min = "not found", 2**31 - 1
    for s in rec["spellings"]:
        sp = db[s["def"]]
        if sp["minVersion"] < best_min:
            best, best_min = sp["spelling"], sp["minVersion"]
    return best

def generate(db, dialect):
    langs = [n for n, r in db.items() if isinstance(r, dict) and "DirectiveLanguage" in r.get("!superclasses", [])]
    assert langs
    ns = db[sorted(langs, key=natural_key)[0]]["cppNamespace"]
    out = []
    clauses = sorted((n for n, r in db.items() if isinstance(r, dict) and "Clause" in r.get("!superclasses", [])), key=natural_key)
    for cn in clauses:
        c = db[cn]
        vals = c["allowedClauseValues"]
        if not vals:
            continue
        enum = c["enumClauseValue"]
        defs = []
        for i, v in enumerate(vals):
            r = db[v["def"]]
            if not r["isUserValue"]:
                continue
            name = (r["name"] if r.get("name") is not None else spelling_for_identifier(db, r)).replace(" ", "_")
            low = name.lower()
            val = low[0].upper() + low[1:]
            d = enum + name
            out.append('def %s : I32EnumAttrCase<"%s", %d, "%s">;\n' % (d, val, i, name))
            defs.append(d)
        out.append("def %s: I32EnumAttr<\n  \"Clause%s\",\n  \"%s Clause\",\n  [%s]> {\n" % (enum, enum, enum, ", ".join(defs)))
        out.append('    let cppNamespace = "::mlir::%s";\n    let genSpecializedAttr = 0;\n}\n' % ns)
        out.append('def %sAttr : EnumAttr<%s_Dialect, %s, "%s">;\n' % (enum, dialect, enum, enum.lower()))
    return "".join(out)

db = json.load(open(sys.argv[1]))
want = generate(db, sys.argv[2])
got = open(sys.argv[3]).read()
if want == got:
    print("equal", want.count("\n"), "lines")
else:
    for i, (a, b) in enumerate(zip(want.split("\n"), got.split("\n"))):
        if a != b:
            print("differs line", i + 1, repr(a), repr(b)); break
    else:
        print("differs in length")
    sys.exit(1)

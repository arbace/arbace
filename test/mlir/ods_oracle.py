# bin/repr-mlir ods oracle's comparison (doc/mlir/ODS.md), by hand only: llvm-tblgen --dump-json's records against
# Arbace's TableGen's, record for record and field for field.
#   compare FILES.TSV REFDIR MINEDIR   a line per file of FILES.TSV (LABEL TAB ...): LABEL equal | both-fail |
#                                      arbace-fails | tblgen-fails | differs RECORD FIELD (the first, in sorted order)
#   compare-one REF.json MINE.json     the same verdict for two files, without the label
import json, os, sys

def first_difference(a, b):
    for name in sorted(set(a) | set(b)):
        if name not in a or name not in b:
            return name, "(record)"
        ra, rb = a[name], b[name]
        if ra == rb:
            continue
        if not isinstance(ra, dict) or not isinstance(rb, dict):
            return name, "(value)"
        for field in sorted(set(ra) | set(rb)):
            if field not in ra or field not in rb or ra[field] != rb[field]:
                return name, field
    return None

def verdict(ref, mine):
    r, m = os.path.exists(ref), os.path.exists(mine)
    if not r and not m:
        return "both-fail"
    if not m:
        return "arbace-fails"
    if not r:
        return "tblgen-fails"
    with open(ref, "rb") as f:
        tr = f.read()
    with open(mine, "rb") as f:
        tm = f.read()
    if tr == tm:
        return "equal"
    d = first_difference(json.loads(tr), json.loads(tm))
    if d is None:
        return "differs (text) (layout)"
    return "differs %s %s" % (d[0].replace(" ", "_"), d[1].replace(" ", "_"))

def main():
    if sys.argv[1] == "compare":
        files, refdir, minedir = sys.argv[2:5]
        with open(files) as f:
            for line in f:
                label = line.split("\t")[0]
                n = label.replace("/", "_") + ".json"
                print(label, verdict(os.path.join(refdir, n), os.path.join(minedir, n)))
    elif sys.argv[1] == "compare-one":
        print(verdict(sys.argv[2], sys.argv[3]))
    else:
        sys.exit("ods_oracle.py compare|compare-one ...")

main()

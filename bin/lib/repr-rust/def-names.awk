# def-names.awk: rustc's name of each item, associated item, closure and inline const of a crate, `L:C PATH` a line in the order of their
# DefIndexes, from its -Zunpretty=hir-tree (bin/rust-front dup-check --rustc, a program's `//@ ` lines; doc/rust/FRONTEND-SURVEY.md, "As built: the numbers of definitions").
#   awk -v file=NAME.rs -f def-names.awk NAME.tree | sort -n | cut -f2
# The place: `-` for a definition of no text of the file's; a closure's is its declaration's, an inline const's its expression's, a derived impl's
# the trait's name in the derive. Left out: imports, macros, and what a run names nowhere (fields, variants, constructors, parameters, the
# anonymous constants of lengths, counts and discriminants).
function indent(s) { match(s, /^ */); return RLENGTH }
function say(p, s,    n, at) {
  if (p in seen) return
  seen[p] = 1; n = p; sub(/ .*/, "", n); sub(/^[0-9]+ ~ [^:]*(::)?/, "", p)
  sub(/^ *(fn_decl_)?span: /, "", s); at = "-"
  if (index(s, file ":") == 1) { s = substr(s, length(file) + 2); split(s, a, ":"); at = a[1] ":" a[2] }
  print n "\t" at " " p
}
{ i = indent($0); for (k in pend) if (i < k + 0) delete pend[k] }
/^ *([a-z_]+: )?([A-Za-z]+\()?(Item|ImplItem|TraitItem|ForeignItem|Closure|ConstBlock) \{$/ { kind = ($0 ~ /ConstBlock/) ? 2 : 1; next }
/^ *(owner_id|def_id): DefId\(0:/ {
  s = $0; sub(/^.*DefId\(0:/, "", s); sub(/\),?$/, "", s)
  if (kind == 2) { cp[++nc] = s; ci[nc] = i } else if (kind == 1) pend[i] = s
  kind = 0; next }
/^ *kind: (Macro|Use|ExternCrate)\($/ { delete pend[i] }
/^ *fn_decl_span: / && (i in pend) { say(pend[i], $0); delete pend[i]; next }
/^ *span: / { while (nc > 0 && i < ci[nc]) { say(cp[nc], $0); nc-- } if (i in pend) { say(pend[i], $0); delete pend[i] } }

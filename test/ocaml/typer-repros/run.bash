#!/bin/bash
# queue 546 (test/ocaml/typer-repros/run.bash [ROOT [STDLIB-BUILD]], ROOT this checkout by default; the weekly step ocaml-typer-repros): the samples of the typer's fixes for ppxlib's ast/versions.ml and
# astlib's migrations, each ocamlc accepts, each typed by ROOT's typer (arbace.repr.ocaml.typer lambda) must be accepted: a record's
# first label qualified by find_record_qual (c0), constrained abbreviations expanded by instance (c1), a declaration's nodes all generic
# (c4), no abbreviation memo under GADT equations (c5, c12), a package type's nested constraints (c15, c19, c20, c21), a parameter that unpacks a module scoped so its types leaving
# the function expand, and an object not linked to a scoped module's abbreviation (c24, c25), a functor applied to a structure whose GADT constructor names its parameter (c26_nondep_generic), a destructive type substitution over a signature whose module names a sibling module's module type (c27_with_module_destructive, queue 547), two package types alike under different paths (c28_package_subtype, queue 547), a recursive function's return constraint in its approximation (c29_letrec_approx, queue 547), a destructive substitution inside a functor's signature (c30_subst_functor_sig, queue 547), the more-general check through an abbreviation (c31_moregen_abbrev, queue 547), an abstract type's covariance annotation under the relaxed value restriction (c32_abstract_covariant, queue 547), a record copied from (`with`) disambiguated by the expected type (c33_record_with_expected, queue 547), a module bound to a submodule of a functor's parameter, no alias (c34_functor_arg_alias, queue 547), a with-constraint on a submodule's type (c35_with_submodule_type, queue 547), a GADT indexed by an existential's row refined by a pattern (c36_gadt_row_index, queue 547), a constructor's arguments matched by a pattern constrained by their tuple (c37_construct_tuple_constraint, queue 548), an explicitly polymorphic annotation's wildcard filled by the definition (c38_poly_annot_wildcard, queue 548), a class's abbreviation expanded at its own level, its declaration's parameter kept generic (c39_expand_level, 2026-12-23: typing-labels/mixin2's shape), a method named twice in an object type at one type (c40_method_twice), a class whose instance variable is typed by an unconstrained abbreviation of its parameter, each object at its own type (c41_class_abbreviation), a functor's classes at its instances (c42_functor_class), a definition's named type variables, right uses (c43_named_variables), locally abstract types in their scope (c44_newtype_scope), classes included in their specification (c45_class_inclusion), a recursive alias in a declaration (c46_recursive_alias), a class type's method universal in its own variables (c47_method_univars; c42 to c47 2026-12-23, doc/ocaml/TYPER.md section 33), a class whose parameter is its own type (c48_self_parameter, section 34), names of type variables with an underscore that are allowed (c49_tyvar_names, section 34); the directories of units:
# m1 to m5 (below). STDLIB-BUILD: the
# native stdlib's build directory (bin/oi stdlib's .tmp/oi/stdlib-native-build by default).
D=$(cd "$(dirname "$0")" && pwd); root=$(cd "$D/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/host.bash"
ARBACE_HOST_EXE=$(arbace_host_exe) || exit 1; export ARBACE_HOST_EXE
ROOT=${1:-$root}; L=${2:-$ROOT/.tmp/oi/stdlib-native-build}; fail=0
[ -f "$L/stdlib.mli" ] || { echo "typer-repros: no native library $L (bin/oi stdlib)" >&2; exit 1; }
W=$(mktemp -d "${TMPDIR:?}/t546.XXXX") || exit 1
for f in "$D"/*.ml; do
  n=$(basename "$f"); cp "$f" "$W/"
  if (cd "$W" && ARBACE_PATH=$ROOT "$ARBACE_HOST_EXE" -m arbace.repr.ocaml.typer lambda --simplify --stdlib "$L" --file "$n" "$n" > /dev/null 2> "$n.err"); then echo "ok $n"
  else echo "FAIL $n: $(grep -v '^Execution\|^$\|Full report\|edn$' "$W/$n.err" | head -1 | cut -c1-160)"; fail=1; fi
done
# a directory of units (its file `units`: their order), each typed against the earlier ones' native .cmi (--cmi-out), as the suite's native
# path types a program's units: m1, an alias in a unit's interface to a module inside an earlier sibling (queue 546b, env's find-unit);
# m2, a class whose methods name a module of its unit, inherited from another unit (queue 546b, env's subst-items); m3, an interface
# (.mli, typed with --intf) whose class inherits another unit's class read inside it (queue 546b, nested with-unit-stamps); m4, a method!
# without a type overriding an inherited polymorphic method (queue 546b, typeclass's first pass); m6, `include module type of F (struct ... end)` whose module type names F's parameter, read from another unit (queue 547, nondep of module types); m7, a class of an opened module inherited unqualified (queue 547, open-components); m8, a value typed by another unit's class, re-exported through a unit without an interface (queue 547, components' class paths); m9, a signature's module aliases kept by a destructive type substitution over it (base's `include (Shadow_stdlib : module type of struct include Shadow_stdlib end ... with type 'a ref := 'a ref)`), a value of the alias's target's submodule then translated (queue 548, typemod's rewrite-mty); m5, a class type whose methods name
# a module of its unit, inherited by another unit's interface (queue 546b, subst-items)
for d in "$D"/*/; do
  [ -f "$d/units" ] || continue
  n=$(basename "$d"); w=$W/$n; mkdir -p "$w"; cp "$d"/*.ml* "$w/"; ok=1
  for u in $(cat "$d/units"); do
    x="--cmi-out $w/${u%.ml}.cmi.ae"; [ -f "$w/${u%.ml}.mli" ] && x=--intf
    (cd "$w" && ARBACE_PATH=$ROOT "$ARBACE_HOST_EXE" -m arbace.repr.ocaml.typer lambda --simplify --stdlib "$L" --include "$w" $x --file "$u" "$u" > /dev/null 2> "$w/$u.err") || { ok=0; echo "FAIL $n/$u: $(grep -v '^Execution\|^$\|Full report\|edn$' "$w/$u.err" | head -1 | cut -c1-160)$(grep -o 'StackOverflowError' "$w/$u.err" | head -1)"; fail=1; break; }
  done
  [ $ok = 1 ] && echo "ok $n"
done
# refused/ (2026-12-23): programs ocamlc 5.5.0 refuses where it catches Ctype.Unify and raises an Error of its own; each must be refused
# by the typer's own type error (env's type-error), not by an escaped Unify (a crash) nor accepted
for f in "$D"/refused/*.ml; do
  n=$(basename "$f"); cp "$f" "$W/"
  if (cd "$W" && ARBACE_PATH=$ROOT "$ARBACE_HOST_EXE" -m arbace.repr.ocaml.typer lambda --simplify --stdlib "$L" --file "$n" "$n" > /dev/null 2> "$n.err"); then echo "FAIL refused/$n: accepted"; fail=1
  elif grep -q 'typer.env/type-error ' "$W/$n.err"; then echo "ok refused/$n"
  else echo "FAIL refused/$n: $(grep -v '^$' "$W/$n.err" | head -2 | tr '\n' ' ' | cut -c1-160)"; fail=1; fi
done
# classes.txt (2026-12-23, doc/ocaml/TYPER.md section 35): small programs, each after its line `(*** NAME ***)`, of the rules of classes and of
# what they led to: typed in one process, the answer compared with classes.tsv's: NAME, ok|no (ocamlc 5.5.0's verdict), ocamlc's `-i` or its
# error, and the typer's own signature or error where its words differ (= where not). A crash is an answer of its own, so never a recorded one
# sound.txt and sound.tsv, the same (oi-sound-1224, section 36): programs of what a type system must refuse, and right ones beside them
flat() { cat "$1" 2>/dev/null | tr '\n' ' ' | sed "s/  */ /g; s/ *$//; s/'_weak[0-9]*/'_weak/g"; }
# each set within its time: ends holds definitions the typer once had no end on, so its limit is short. A set stopped by it fails by the name
# of the program it stopped on, the first without a verdict
for set in classes sound ends; do
  C=$W/$set; mkdir -p "$C/p"
  awk -v d="$C/p" '/^\(\*\*\* .* \*\*\*\)$/ {n = $2; next} {print > (d "/" n ".ml")}' "$D/$set.txt"
  cut -f1 "$D/$set.tsv" | sed 's/$/.ml/' > "$C/list"
  [ "$(sort "$C/list")" = "$(ls "$C/p" | LC_ALL=C sort | sort)" ] || { echo "FAIL $set: the programs are not $set.tsv's"; fail=1; }
  limit=${REPROS_LIMIT:-3600}; [ $set = ends ] && limit=${REPROS_ENDS_LIMIT:-300}
  (cd "$C" && ARBACE_PATH=$ROOT timeout -k 10 "$limit" "$ARBACE_HOST_EXE" -m arbace.repr.ocaml.typer sigs --root p --list list --out out --stdlib "$L" > log 2>&1); rc=$?
  [ $rc != 124 ] && [ $rc != 137 ] || { while read -r f; do [ -e "$C/out/$f.err" ] || [ -e "$C/out/$f.sig" ] || break; done < "$C/list"
    echo "FAIL $set: stopped after $limit s, no end on $f"; fail=1; }
  [ $rc = 0 ] || [ $rc = 124 ] || [ $rc = 137 ] || { echo "FAIL $set: $(tail -1 "$C/log" | cut -c1-160)"; fail=1; }
  n=0; bad=0
  while IFS=$'\t' read -r name verdict theirs ours; do
    n=$((n+1)); [ "$ours" = = ] && ours=$theirs
    if [ -s "$C/out/$name.ml.err" ]; then got="no $(flat "$C/out/$name.ml.err")"
    elif [ ! -e "$C/out/$name.ml.sig" ]; then got="no verdict"
    else got="ok $(flat "$C/out/$name.ml.sig")"; fi
    [ "$got" = "$verdict $ours" ] || { echo "FAIL $set/$name: want $verdict $ours"; echo "  got $got" | cut -c1-400; bad=$((bad+1)); fail=1; }
  done < "$D/$set.tsv"
  echo "$set: $((n-bad)) of $n"
done
rm -rf "${W:?}"; [ $fail = 0 ] && echo PASS; exit $fail

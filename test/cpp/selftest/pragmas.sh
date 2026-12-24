# needs-host
# cpp-pack-1223: what the C++ front does with a pragma of any file, an #include's or a macro's too: each file of pragmas/ through the code
# generator, its answer pragmas/expected.tsv's: `ok`, or the class and text of its refusal. Before, a header's `#pragma pack(1)` gave a
# class of 8 bytes in silence, a base and a table pointer took no pack anywhere, `redefine_extname` called the old name, and `GCC error` and `GCC
# poison` passed. What the pragmas of nothing.cpp say changes nothing here, as in g++ 15.2. No compiler.
. "$(dirname "$0")/lib.bash"
d=$root/test/cpp/selftest/pragmas
cd "$root" || exit 1
for f in "$d"/*.cpp; do n=$(basename "$f" .cpp); mkdir -p "$t/$n"; printf '%s\tc++20\t%s\n' "$f" "$t/$n"; done > "$t/list"
arbace_tool -m arbace.cpp.codegen gen-batch "$t/list" > "$t/log" 2>&1 || die "gen-batch: $(tail -2 "$t/log")"
while IFS=$'\t' read -r _ _ o; do
  n=$(basename "$o"); if [ -s "$o/gen.refused" ]; then printf '%s\t%s\n' "$n" "$(tr '\t\n' '  ' < "$o/gen.refused")"; elif [ -s "$o/gen.ll" ]; then printf '%s\tok\n' "$n"; else printf '%s\tnothing\n' "$n"; fi
done < "$t/list" | sed 's/ *$//' > "$t/got"
while IFS= read -r l; do if grep -qxF -- "$l" "$t/got"; then ok "$l"; else bad "$l: got $(grep "^${l%%$'\t'*}"$'\t' "$t/got" | cut -f2)"; fi; done < "$d/expected.tsv"
[ "$(wc -l < "$t/got")" = "$(wc -l < "$d/expected.tsv")" ] || bad "expected.tsv has not a line a file"
finish

# Python: the native reader's dumps (parsecheck dump, --full's too), converted by repr/python (convert-full: printed from the
# tokens; convert: mode :lines' forms). Sourced by bin/read-print-diff with $root and $W set.
full_read() {
  (cd "$W/in" && ls) > "$W/list"
  { arbace_tool -m arbace.repr.python.parsecheck dump --base "$W/in" --list "$W/list" --out "$W/dl" > "$W/dl.tsv"
    arbace_tool -m arbace.repr.python.parsecheck dump --base "$W/in" --list "$W/list" --out "$W/df" --full > "$W/df.tsv"
    arbace_tool -m arbace.repr.python convert-full --dumps "$W/df" --lines "$W/dl" --forms "$W/full" --printed "$W/printed" --tsv "$W/cf.tsv"
    awk -F'\t' '$2 != "ok"' "$W/dl.tsv" "$W/df.tsv" "$W/cf.tsv"; } > "$W/full.log" 2>&1
}
lines_read() { arbace_tool -m arbace.repr.python convert --dumps "$W/dl" --forms "$W/lines" --printed "$W/printed-lines" --tsv "$W/cl.tsv" > "$W/lines.log" 2>&1; }

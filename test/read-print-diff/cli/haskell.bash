# Haskell: the native reader (its dumps and forms; files named relative, as the native read's sysroot maps an absolute path),
# mode :full printed in the full layout; mode :lines' forms. Sourced by bin/read-print-diff with $root and $W set.
full_read() {
  { (cd "$W/in" && "$root/bin/repr-haskell" read --reader native --full -o "$W/full" *)
    "$root/bin/repr-haskell" print -o "$W/pr" --layout full $(find "$W/full/forms" -name '*.ae'); } > "$W/full.log" 2>&1
  mkdir -p "$W/printed"; find "$W/pr" -type f -name '*.hs' | while read -r f; do cp "$f" "$W/printed/${f##*/}"; done
}
lines_read() { (cd "$W/in" && "$root/bin/repr-haskell" read --reader native -o "$W/ln" *) > "$W/lines.log" 2>&1; rm -rf "$W/lines"; cp -r "$W/ln/forms" "$W/lines"; }

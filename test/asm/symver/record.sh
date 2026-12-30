#!/bin/bash
# bin/repr-asm symver-check --record GENKSYMS, by hand: what a kernel's own genksyms says of our texts (texts.txt), into want.txt: each export's number. X(NAME) is an export; a text that begins with a line's mark has ~ for the end of a line.
# (Two functions declared in one declaration make the tool take memory without end: it runs with a limit of 1 GiB and ten seconds, and no text here has such a line.)
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd) tool=$1
while IFS= read -r l; do
  case $l in "--- "*) echo "$l"; continue ;; esac
  sed 's/X(\([a-z0-9_]*\))/__GENKSYMS_EXPORT_SYMBOL(\1);/g; /^# /s/~/\n/g' <<<"$l" | (ulimit -v 1048576; timeout 10 "$tool" -D 2>/dev/null)
done < "$here/texts.txt" > "$here/want.txt.new"
mv "$here/want.txt.new" "$here/want.txt"

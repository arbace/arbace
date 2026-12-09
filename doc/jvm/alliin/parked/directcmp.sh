#!/bin/sh
# Compare a probe class against the reference build directly, bypassing both javap caches.
REF=/root/vf-wt/2/corpus/.roundtrip-cache/refflat
W=$1; shift
for c in "$@"; do
    a=$(javap -p -c -constants "$W/probe/$c.class" 2>/dev/null | sed "1{/^Compiled from /d}" | sed "s/#[0-9][0-9]*/#/g; s/ \{1,\}\/\// \/\//")
    b=$(javap -p -c -constants "$REF/$c.class" 2>/dev/null | sed "1{/^Compiled from /d}" | sed "s/#[0-9][0-9]*/#/g; s/ \{1,\}\/\// \/\//")
    if [ -z "$a" ] || [ -z "$b" ]; then echo "MISSING $c"; elif [ "$a" = "$b" ]; then echo "IDENTICAL $c"; else echo "DIFF      $c  ($(diff <(printf '%s\n' "$b") <(printf '%s\n' "$a") | grep -cE '^[<>]') lines)"; fi
done

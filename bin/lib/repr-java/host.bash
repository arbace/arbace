# repr/java's host as the provenance files name it (doc/classes/JAVA-FRONTEND-SURVEY.md, "As built:
# JN5", "As built: JN6"): javac's tool executable, the only host of repr/java's read since JN6 (until
# then the frozen JVM too, REPR_JAVA_HOST=jvm, with these functions in bin/lib/frozen.bash). Sourced,
# with $root set to the repository root, by the provenance writers (bin/jrt-convert,
# bin/clojure-tests --java-fixtures, bin/javac-vendor). Here, under bin/lib/repr-java, the check
# scripts' directory, so that the tool's key (bin/lib/javac-key.bash) does not hold them. Defines:
#
#   repr_java_host     "arbace-javac KEY": javac's tool executable (REPR_JAVA_EXE, default
#                      target/arbace-go/<arch>/arbace-javac) by the key of its sources (JFS30 (b): two
#                      builds of one commit name it alike), refused when the tool is not built from
#                      the checkout's sources (REPR_JAVA_STALE_OK=1 warns instead)
#   repr_java_platform the platform javac on Arbace attributes against, as the provenance's :jdk
#                      names it (JFS35 (b), JN6; until then `java -version`'s first line): "platform
#                      SHA-256" of its pin, jdk/javac/platform.sha256 (jdk26u's build tree's
#                      exploded modules with the jmods' descriptors, bin/javac-vendor platform)
#   repr_java_provenance_same A B
#                      provenance files A and B the same but for the converter's :host line,
#                      which names the tool that wrote the file (its sources' key), not what the
#                      forms are (JFS32): verify requires the rest byte for byte and reports the host
#   repr_java_reader_hash
#                      the SHA-256 the provenance files give repr/java as converter: of its reader's
#                      sources, what converts Java into forms (arbace/repr/java.ae and convert, its
#                      interfaces tree and attr (JFS66 (b)) and model (JFS75 (b)),
#                      javac, jtypes, resolve, forms, names, layout, full) and bin/repr-java; not the
#                      printer or the round trip's comparator, which change no forms (PRINTER-NOTES.md,
#                      JP1); since JN9f (JFS120 (b)) also the native front end the vendoring tools read
#                      with (the parser and lexer, the native provider and its tiers, the class file
#                      reader, the read without javac's split); since JN10 (write-ahead) the platform
#                      interface and the java.base pack it reads (platform, jdk/platform/java.base.decls)
#                      and javac's door and tree half (javac_hook, javac_tree); since JN10 part 1 the rest of
#                      javac's half (javac_attr, javac_nattr, javac_model, javac_read)
#   repr_java_vendor_read
#                      the vendoring tools' read (JFS120 (b), doc/classes/JAVA-FRONTEND-SURVEY.md, "As
#                      built: JN9f"): native (the default), bin/repr-java read --no-javac, the native
#                      parser's trees and the native provider's answers, a file that meets what only
#                      javac answers read again by javac (the fallback, counted); javac
#                      (REPR_JAVA_VENDOR_READ=javac), javac's attributed trees, as before JN9f. The
#                      provenance files name it (:read)
#   repr_java_vendor_read_opts
#                      bin/repr-java read's options for that read (--no-javac, or none)
#   repr_java_nojavac_take OUT DEST
#                      a read without javac's report, OUT/repr-java-nojavac.edn, moved to DEST (so that
#                      the forms' directory holds forms alone; the read's log has its line, "no javac:
#                      N files, N native, N fallbacks to javac; {reason n}"); nothing for javac's read

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
repr_java_host() {
  local e k
  e=${REPR_JAVA_EXE:-$root/target/arbace-go/$(case $(uname -m) in aarch64) echo arm64 ;; *) echo amd64 ;; esac)/arbace-javac}
  [ -x "$e" ] || { echo "repr_java_host: no javac tool executable $e (bin/javac-vendor build)" >&2; return 1; }
  . "$root/bin/lib/javac-key.bash"
  k=$(arbace_javac_fresh repr_java_host "$e") || return 1
  echo "arbace-javac $k"
}

repr_java_platform() {
  [ -f "$root/jdk/javac/platform.sha256" ] || { echo "repr_java_platform: no jdk/javac/platform.sha256" >&2; return 1; }
  echo "platform $(sha256sum < "$root/jdk/javac/platform.sha256" | cut -c1-64)"
}

repr_java_provenance_same() {
  local a b st
  a=$(mktemp) && b=$(mktemp) || return 1
  grep -v '^ *:host ' "$1" > "$a"; grep -v '^ *:host ' "$2" > "$b"
  cmp -s "$a" "$b"; st=$?
  rm -f "$a" "$b"
  return $st
}

repr_java_reader_hash() {
  (cd "$root" && for f in arbace/repr/java.ae arbace/repr/java/{attr,convert,forms,full,javac,jtypes,layout,model,names,resolve,tree}.ae \
                          arbace/repr/java/{classfile,decls,expr,infer,lex,nattr,overload,parse,scope,sym,types}.ae \
                          arbace/repr/java/{platform,javac_hook,javac_tree,javac_attr,javac_nattr,javac_model,javac_read}.ae \
                          jdk/platform/java.base.decls bin/repr-java; do
     echo "$f"; done | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-64)
}

repr_java_vendor_read() {
  case ${REPR_JAVA_VENDOR_READ:-native} in
    native|javac) echo "${REPR_JAVA_VENDOR_READ:-native}" ;;
    *) echo "repr_java_vendor_read: REPR_JAVA_VENDOR_READ is native or javac, not $REPR_JAVA_VENDOR_READ" >&2; return 1 ;;
  esac
}

repr_java_vendor_read_opts() {
  local r
  r=$(repr_java_vendor_read) || return 1
  [ "$r" = native ] && echo --no-javac
  return 0
}

repr_java_nojavac_take() {
  local out=$1 dest=$2 f
  f=$out/repr-java-nojavac.edn
  [ -f "$f" ] || return 0
  mkdir -p "$dest"
  mv "$f" "$dest/repr-java-nojavac.edn"
}

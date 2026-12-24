# bin/oi's tool mode (queue 511): sourced by bin/oi. A row of header.awk's tool mode (@tool=NAME in its environment) runs one of
# ocamltest's tools as Arbace's own program on oi, judged by the test's own .reference: oi_tool_prog NAME ID D COPY prepares the row
# (the test's files, the tool's program as the row's D/U.ae), tool_output NAME ID D OUT judges the tool's side output beside the
# row's. Outside bin/oi, so its edits leave native_key alone (queue 480's finding 2). Tools: objinfo (header.awk's objinfo mode); ocamltex
# and toplevel (queue 529, header.awk's toplevel modes: the toplevel on oi, toplevel_build); dumpobj and cmo (queue 532, header.awk's
# dumpobj mode and the objinfo mode's .cmo: ocamlc on oi, bytecomp_build). Also (queue 528) header.awk's complete-exe mode's script
# (@runscript=FILE:NAME): runscript_of ENV, the runners' (bin/oi's oi_one and o2j_alone) way to run it.

# tool_of ENV: the row's tool (@tool=NAME), else nothing
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
tool_of() { local kv; for kv in $1; do case $kv in @tool=*) echo "${kv#@tool=}" ;; esac; done; }

OIOBJ=$OI_DIR/objinfo
export OIOBJ

# objinfo_build: the standard library's .cmi files the compiles of oiobjinfo read (ocamltest's `-nostdlib -I stdlib`), made on oi by
# test/ocaml/ocamldoc/oicmi.ml as ocamldoc_build makes them (ocamldoc_cmis), in .tmp/oi/objinfo/stdlib, once a library (native_key's)
# and source; a lock keeps the check's jobs to one build. Status 0, else 1 with the reason on the standard output
objinfo_build() {
  [ "${NATIVE:-0}" = 1 ] || { echo "objinfo: on the native path alone"; return 1; }
  local w=$OIOBJ key
  key=$({ cat "$LIB/key"; sha256sum "$TOP"/stdlib/*.mli "$TOP/stdlib/StdlibModules" "$TOP/stdlib/expand_module_aliases.awk" "$root/test/ocaml/ocamldoc/oicmi.ml"; declare -f objinfo_build ocamldoc_unit ocamldoc_cmis; } | sha256sum | cut -d' ' -f1)
  mkdir -p "$OI_DIR"
  (
    flock 8
    [ -f "$w/key" ] && [ "$(cat "$w/key")" = "$key" ] && exit 0
    [ -f "$w/failed.key" ] && [ "$(head -1 "$w/failed.key")" = "$key" ] && { sed -n 2p "$w/failed.key"; exit 1; }
    oifail() { printf '%s\n%s\n' "$key" "$1" > "$w/failed.key"; echo "$1"; exit 1; }
    rm -rf "$w"; mkdir -p "$w/cmi"
    cp "$root/test/ocaml/ocamldoc/oicmi.ml" "$w/cmi/"
    # (ocamldoc_unit lists a failure in $ODOC/failed.txt)
    ODOC=$w; : > "$w/failed.txt"
    ocamldoc_unit "$w/cmi" oicmi || oifail "objinfo: typer: oicmi: $(cut -f2 "$w/failed.txt" | head -c 200)"
    complib_need "$w/cmi/Oicmi.ae" > "$w/cmi/units.txt"
    local miss; miss=$(lib_missing $(cat "$w/cmi/units.txt")); [ -z "$miss" ] || oifail "objinfo: $miss"
    local cw; cw=$(ocamldoc_cmis "$w") || oifail "objinfo: ${cw#ocamldoc: }"
    echo "$key" > "$w/key"
  ) 8> "$OI_DIR/objinfo.lock"
}

# the toplevel on oi (queue 529, DECISION 528-7 (a); doc/ocaml/OCAML-SURVEY.md "As built: queue 529"): compiler-libs' ocamltoplevel,
# OCaml 5.5.0's toplevel/ (ocamltoplevel_SOURCES' bytecode units, the Makefile's order) with Arbace's own topeval.ml (a phrase's Lambda
# loaded by oi's Dynlink externals, test/ocaml/toplevel/topeval.ml) and trace.ml (no code pointer to patch), and tools/ocamltex on it
TOPLIB=$OI_DIR/toplevel
TOPLIB_UNITS="genprintval topcommon topeval trace toploop topprinters topdirs topmain"
export TOPLIB TOPLIB_UNITS

# toplevel_build: the toplevel's units typed and translated natively in .tmp/oi/toplevel/src (each against its .mli: topeval's,
# trace's and topmain's the shared toplevel/*.mli, as the Makefile copies them) with compiler-libs', Unix's and Str's interfaces, and
# tools/ocamltex.ml (with its .mli, -no-alias-deps as the Makefile compiles it) in .tmp/oi/toplevel/tex, once a library (its key,
# native_key's) and source; a lock keeps the check's jobs to one build. Status 0, else 1 with the reason on the standard output
toplevel_build() {
  [ "${NATIVE:-0}" = 1 ] || { echo "toplevel: on the native path alone"; return 1; }
  local w=$TOPLIB key
  key=$({ cat "$LIB/key"; sha256sum "$TOP"/toplevel/*.ml* "$TOP"/toplevel/byte/*.ml "$root"/test/ocaml/toplevel/*.ml "$TOP"/tools/ocamltex.ml*; declare -f toplevel_build toplevel_unit; echo "$TOPLIB_UNITS"; } | sha256sum | cut -d' ' -f1)
  mkdir -p "$OI_DIR"
  (
    flock 8
    [ -f "$w/key" ] && [ "$(cat "$w/key")" = "$key" ] && exit 0
    [ -f "$w/failed.key" ] && [ "$(head -1 "$w/failed.key")" = "$key" ] && { sed -n 2p "$w/failed.key"; exit 1; }
    tlfail() { printf '%s\n%s\n' "$key" "$1" > "$w/failed.key"; echo "$1"; exit 1; }
    rm -rf "${w:?}"; mkdir -p "$w/src" "$w/tex"
    local m
    for m in genprintval topcommon toploop topprinters topdirs; do cp "$TOP/toplevel/$m.ml" "$TOP/toplevel/$m.mli" "$w/src/"; done
    cp "$TOP"/toplevel/topeval.mli "$TOP"/toplevel/trace.mli "$TOP"/toplevel/topmain.mli "$TOP/toplevel/byte/topmain.ml" \
       "$root/test/ocaml/toplevel/topeval.ml" "$root/test/ocaml/toplevel/trace.ml" "$w/src/"
    cp "$TOP/tools/ocamltex.ml" "$TOP/tools/ocamltex.mli" "$w/tex/"
    : > "$w/failed.txt"
    { for m in $TOPLIB_UNITS; do echo "$w/src $m"; done; echo "$w/tex ocamltex --no-alias-deps"; } |
      xargs -r -L 1 -P "${OI_LIB_JOBS:-3}" bash -c 'toplevel_unit "$1" "$2" "${3:-}" || true' _ || tlfail "toplevel: xargs failed"
    [ -s "$w/failed.txt" ] && tlfail "toplevel: typer: $(head -1 "$w/failed.txt" | tr '\t' ' ' | head -c 200)"
    for m in $TOPLIB_UNITS; do echo "$w/src/$(echo "${m:0:1}" | tr a-z A-Z)${m:1}.ae"; done > "$w/units.txt"
    local miss; miss=$(lib_missing $(cat "$w/units.txt") "$w/tex/Ocamltex.ae"); [ -z "$miss" ] || tlfail "toplevel: $miss"
    echo "$key" > "$w/key"
  ) 8> "$OI_DIR/toplevel.lock"
}

# toplevel_unit DIR UNIT [FLAG]: DIR/UNIT.ml typed and translated natively (against its .mli) into DIR/Unit.ae, or listed in
# $TOPLIB/failed.txt
toplevel_unit() {
  local d=$1 m=$2 fl=${3:-} M; M="$(echo "${m:0:1}" | tr a-z A-Z)${m:1}"
  if (cd "$d" && OI_TYPER_TIMEOUT=${OI_LIB_TIMEOUT:-240} typer_ns lambda --simplify --debug --intf $fl --stdlib "$(native_dir)" \
        --include "$d:$TOPLIB/src:$COMPLIB:$UNIXLIB:$STRLIB" --file "$m.ml" "$m.ml" > "$M.ae.new" 2> "$m.typer.err"); then
    mv "$d/$M.ae.new" "$d/$M.ae"; return 0
  fi
  rm -f "${d:?}/${M:?}.ae.new"; printf '%s\t%s\n' "$m" "$(typer_err_text "$d/$m.typer.err")" >> "$TOPLIB/failed.txt"; return 1
}

# toplib_need DUMP...: the toplevel's units the dumps require and those they require, in TOPLIB_UNITS' order
toplib_need() {
  local -A seen; local q=() m u M
  for u in "$@"; do while read -r m; do [ -n "$m" ] && q+=("$m"); done <<< "$(dump_required "$u")"; done
  while [ ${#q[@]} -gt 0 ]; do
    m=${q[0]}; q=("${q[@]:1}"); [ -n "${seen[$m]:-}" ] && continue; seen[$m]=1
    [ -f "$TOPLIB/src/$m.ae" ] || continue
    while read -r u; do [ -n "$u" ] && q+=("$u"); done <<< "$(dump_required "$TOPLIB/src/$m.ae")"
  done
  for m in $TOPLIB_UNITS; do M="$(echo "${m:0:1}" | tr a-z A-Z)${m:1}"; [ -n "${seen[$M]:-}" ] && echo "$TOPLIB/src/$M.ae"; done
}

# env_val ENV KEY: the value of KEY=VALUE (an @KEY of header.awk's) in a row's environment, else nothing
env_val() { local kv; for kv in $1; do case $kv in "$2="*) echo "${kv#"$2"=}" ;; esac; done; }

export -f toplevel_build toplevel_unit toplib_need env_val

# the bytecode tools on oi (queue 532, DECISION 528-13 (a); doc/ocaml/OCAML-SURVEY.md "As built: queue 532"): ocamlc itself, OCaml
# 5.5.0's driver/main.ml over compiler-libs' ocamlcommon (bin/oi's COMPLIB_UNITS and the rest of comp_SOURCES: opcodes, makedepend,
# compile_common) and ocamlbytecomp (ocamlbytecomp_SOURCES), all unmodified, and tools/dumpobj on them; the units the Makefile
# generates made as it makes them: opcodes.ml and tools/opnames.ml by tools/make_opcodes (the native ocamllex's, run on oi) over
# runtime/caml/instruct.h, opcodes.mli by the typer's `ocamlc -i` (`types`), bytecomp/byterntm.ml by the native ocamllex
BCLIB=$OI_DIR/bytecomp
BCLIB_UNITS="opcodes makedepend compile_common byterntm instruct bytegen printinstr emitcode bytelink bytelibrarian bytepackager errors compile maindriver"
export BCLIB BCLIB_UNITS

# bytecomp_build: the units above, driver/main.ml (ocamlc) and tools/opnames.ml and dumpobj.ml typed and translated natively in
# .tmp/oi/bytecomp/src (each against its .mli) with compiler-libs' interfaces, once a library (its key, native_key's) and source; a lock
# keeps the check's jobs to one build. Status 0, else 1 with the reason on the standard output
bytecomp_build() {
  [ "${NATIVE:-0}" = 1 ] || { echo "bytecomp: on the native path alone"; return 1; }
  local w=$BCLIB key
  key=$({ cat "$LIB/key"; sha256sum "$TOP"/bytecomp/*.ml* "$TOP"/driver/*.ml* "$TOP"/tools/make_opcodes.mll "$TOP"/tools/opnames.mli "$TOP"/tools/dumpobj.ml* "$TOP/runtime/caml/instruct.h"; declare -f bytecomp_build bytecomp_unit; echo "$BCLIB_UNITS"; } | sha256sum | cut -d' ' -f1)
  mkdir -p "$OI_DIR"
  (
    flock 8
    [ -f "$w/key" ] && [ "$(cat "$w/key")" = "$key" ] && exit 0
    [ -f "$w/failed.key" ] && [ "$(head -1 "$w/failed.key")" = "$key" ] && { sed -n 2p "$w/failed.key"; exit 1; }
    bcfail() { printf '%s\n%s\n' "$key" "$1" > "$w/failed.key"; echo "$1"; exit 1; }
    rm -rf "${w:?}"; mkdir -p "$w/src" "$w/gen"
    local m lib=${LIB_NATIVE:-$LIB}
    # the generated units (the Makefile's rules for bytecomp/opcodes.ml, bytecomp/opcodes.mli, tools/opnames.ml, bytecomp/byterntm.ml)
    "$root/bin/repr-ocaml" ocamllex -q -o "$w/gen/make_opcodes.ml" "$TOP/tools/make_opcodes.mll" > "$w/gen/ocamllex.log" 2>&1 \
      && "$root/bin/repr-ocaml" ocamllex -q -o "$w/src/byterntm.ml" "$TOP/bytecomp/byterntm.mll" >> "$w/gen/ocamllex.log" 2>&1 \
      || bcfail "bytecomp: the native ocamllex: $(head -c 200 "$w/gen/ocamllex.log" | tr '\n\t' '  ')"
    (cd "$w/gen" && typer_ns lambda --simplify --stdlib "$(native_dir)" --file make_opcodes.ml make_opcodes.ml > Make_opcodes.ae 2> typer.err) \
      || bcfail "bytecomp: typer make_opcodes: $(typer_err_text "$w/gen/typer.err")"
    for m in opcodes opnames; do
      (cd "$w/gen" && "$EXE" run "$lib" Make_opcodes.ae -- -$m < "$TOP/runtime/caml/instruct.h" > "$w/src/$m.ml" 2> "$m.err") \
        || bcfail "bytecomp: make_opcodes -$m on oi: $(head -c 200 "$w/gen/$m.err" | tr '\n\t' '  ')"
    done
    (cd "$w/src" && typer_ns types --stdlib "$(native_dir)" --file opcodes.ml opcodes.ml > "$w/gen/opcodes.types" 2> "$w/gen/types.err") \
      || bcfail "bytecomp: typer -i opcodes: $(typer_err_text "$w/gen/types.err")"
    printf '%b\n' "$(sed -n '2s/^ *"\(.*\)"$/\1/p' "$w/gen/opcodes.types")" > "$w/src/opcodes.mli"
    [ -s "$w/src/opcodes.mli" ] || bcfail "bytecomp: opcodes.mli is empty"
    for m in makedepend compile_common errors compile maindriver main; do cp "$TOP/driver/$m.ml" "$TOP/driver/$m.mli" "$w/src/"; done
    for m in instruct bytegen printinstr emitcode bytelink bytelibrarian bytepackager; do cp "$TOP/bytecomp/$m.ml" "$TOP/bytecomp/$m.mli" "$w/src/"; done
    cp "$TOP/bytecomp/byterntm.mli" "$TOP/tools/opnames.mli" "$TOP/tools/dumpobj.ml" "$TOP/tools/dumpobj.mli" "$w/src/"
    : > "$w/failed.txt"
    for m in $BCLIB_UNITS main opnames dumpobj; do echo "$m"; done | xargs -r -L 1 -P "${OI_LIB_JOBS:-3}" bash -c 'bytecomp_unit "$1" || true' _ || bcfail "bytecomp: xargs failed"
    [ -s "$w/failed.txt" ] && bcfail "bytecomp: typer: $(head -1 "$w/failed.txt" | tr '\t' ' ' | head -c 200)"
    for m in $BCLIB_UNITS; do echo "$w/src/$(echo "${m:0:1}" | tr a-z A-Z)${m:1}.ae"; done > "$w/units.txt"
    local miss; miss=$(lib_missing $(cat "$w/units.txt") "$w/src/Main.ae" "$w/src/Opnames.ae" "$w/src/Dumpobj.ae"); [ -z "$miss" ] || bcfail "bytecomp: $miss"
    # each program's units in link order (ocamlc links what a linked unit requires): ocamlc's (driver/main.ml), dumpobj's
    bclib_need "$w/src/Main.ae" > "$w/ocamlc.units"; bclib_need "$w/src/Dumpobj.ae" > "$w/dumpobj.units"
    miss=$(lib_missing $(cat "$w/ocamlc.units" "$w/dumpobj.units")); [ -z "$miss" ] || bcfail "bytecomp: $miss"
    echo "$key" > "$w/key"
  ) 8> "$OI_DIR/bytecomp.lock"
}

# bytecomp_unit UNIT: $BCLIB/src/UNIT.ml typed and translated natively (against its .mli) into Unit.ae, or listed in $BCLIB/failed.txt
bytecomp_unit() {
  local d=$BCLIB/src m=$1 M; M="$(echo "${m:0:1}" | tr a-z A-Z)${m:1}"
  if (cd "$d" && OI_TYPER_TIMEOUT=${OI_LIB_TIMEOUT:-240} typer_ns lambda --simplify --debug --intf --stdlib "$(native_dir)" \
        --include "$d:$COMPLIB" --file "$m.ml" "$m.ml" > "$M.ae.new" 2> "$m.typer.err"); then
    mv "$d/$M.ae.new" "$d/$M.ae"; return 0
  fi
  rm -f "${d:?}/${M:?}.ae.new"; printf '%s\t%s\n' "$m" "$(typer_err_text "$d/$m.typer.err")" >> "$BCLIB/failed.txt"; return 1
}

# bclib_need DUMP...: the units of compiler-libs and of the tool's own (BCLIB_UNITS, then tools/opnames) the dumps require and those
# they require, in link order
bclib_need() {
  local -A seen=(); local q=() m u M own=()
  for u in "$@"; do while read -r m; do [ -n "$m" ] && q+=("$m"); done <<< "$(dump_required "$u")"; done
  while [ ${#q[@]} -gt 0 ]; do
    m=${q[0]}; q=("${q[@]:1}"); [ -n "${seen[$m]:-}" ] && continue; seen[$m]=1
    [ -f "$BCLIB/src/$m.ae" ] || continue
    while read -r u; do [ -n "$u" ] && q+=("$u"); done <<< "$(dump_required "$BCLIB/src/$m.ae")"
  done
  for m in $BCLIB_UNITS opnames; do M="$(echo "${m:0:1}" | tr a-z A-Z)${m:1}"; [ -n "${seen[$M]:-}" ] && own+=("$BCLIB/src/$M.ae"); done
  complib_need "$@" "${own[@]}"; printf '%s\n' "${own[@]}"
}

# bc_stdlib D: D/_stdlib, the standard library's .cmi files made on oi (objinfo_build's) and stdlib/runtime-launch-info as the
# Makefile makes it for a build without mangled runtime names, a NUL then the executable launcher, here a line (Config.launch_method
# is the shebang one, so Bytelink writes no executable launcher: write_header reads the file, its stub is never copied)
bc_stdlib() {
  local d=$1/_stdlib; rm -rf "$d"; mkdir -p "$d"; ln -s "$OIOBJ"/stdlib/* "$d/"
  printf '\000oi: no executable launcher\n' > "$d/runtime-launch-info"
}

# bc_ocamlc D ARG...: ocamlc ARG... on oi in D (driver/main.ml over compiler-libs' bytecomp: bytecomp_build's), its messages (the
# standard output and error, ocamltest's compiler output) in D/compilers.out; its exit status
bc_ocamlc() {
  local d=$1 lib=${LIB_NATIVE:-$LIB}; shift
  # shellcheck disable=SC2046
  (cd "$d" && limited_cpu "$TIMEOUT" "$(oi_wall)" "$EXE" run "$lib" $(cat "$BCLIB/ocamlc.units") "$BCLIB/src/Main.ae" -- "$@") > "$d/compilers.out" 2>&1
}

export -f bytecomp_build bytecomp_unit bclib_need bc_stdlib bc_ocamlc

# oi_tool_prog NAME ID D COPY [ENV [LEVEL]]: the row's program for the tool NAME in its run directory D (ENV the row's environment;
# LEVEL oi, the default, or o2j: the light AOT level's dump, bin/oi's o2j_dump; queue 528), the test's files (COPY, comma-separated: the
# readonly files and the modules) copied from its source directory; objinfo: the standard library's .cmi files linked as D/_stdlib and
# oiobjinfo dumped as a program of the row's path (oi_dump, natively) into D/U.ae, U the test's unit. ocamltex and toplevel (queue 529):
# below; their units in D/tool.units (bin/oi's oi_one runs them before the program). Status 0, else 1 with the reason
oi_tool_prog() {
  local name=$1 id=$2 d=$3 copy=$4 env=${5:-} level=${6:-oi} src base u f why
  src=$(dirname "$TESTS/$id"); base=$(basename "$id"); u=$(echo "${base:0:1}" | tr a-z A-Z)${base:1}
  case $name in
    objinfo)
      why=$(objinfo_build) || { echo "${why:-objinfo: the build failed}"; return 1; }
      for f in $(echo "$copy" | tr ',' ' '); do [ -e "$src/$f" ] && cp -r "$src/$f" "$d/"; done
      ln -sfn "$OIOBJ/stdlib" "$d/_stdlib"
      mkdir -p "$d/_tool"; cp "$root/test/ocaml/objinfo/oiobjinfo.ml" "$d/_tool/"
      if [ "$level" = o2j ]; then
        # (the light AOT level, queue 528: o2j_dump_file's dump, a refusal its error form)
        o2j_dump_file "$d/_tool" oiobjinfo "" complib
        grep -q '^(ocaml/error' "$d/_tool/Oiobjinfo.ae" && { echo "objinfo: $(head -c 200 "$d/_tool/Oiobjinfo.ae" | tr '\n\t"\\' '    ')"; return 1; }
      else
        why=$(oi_dump "$d/_tool" oiobjinfo "" complib) || { echo "objinfo: $why"; return 1; }
      fi
      mv "$d/_tool/Oiobjinfo.ae" "$d/$u.ae"
      # (the test's own source is an input, not the program: oi_one copied it beside)
      return 0 ;;
    ocamltex)
      # tools/ocamltex as ocamltest's script runs it (`ocamltex -repo-root ${ocamlsrcdir} TEST.input -o TEST.output`): the repo root
      # D/_root, its stdlib/ the standard library's .cmi files made on oi (objinfo_build's); the program linked as the Makefile links
      # it, -linkall: every unit of the standard library, Unix, Str, compiler-libs' ocamlcommon (bin/oi's COMPLIB_UNITS) and the toplevel
      why=$(objinfo_build) || { echo "${why:-objinfo: the build failed}"; return 1; }
      why=$(toplevel_build) || { echo "${why:-toplevel: the build failed}"; return 1; }
      for f in $(echo "$copy" | tr ',' ' '); do cp -r "$src/$f" "$d/"; done
      mkdir -p "$d/_root"; ln -sfn "$OIOBJ/stdlib" "$d/_root/stdlib"
      cp "$TOPLIB/tex/Ocamltex.ae" "$d/$u.ae"
      local lib=${LIB_NATIVE:-$LIB} m
      { sed "s|^\([^ ]*\).*|$lib/\1.ae|" "$lib/order.txt"; inc_units "unix str"
        for m in $COMPLIB_UNITS; do echo "$COMPLIB/$(echo "${m:0:1}" | tr a-z A-Z)${m:1}.ae"; done; cat "$TOPLIB/units.txt"; } > "$d/tool.units"
      return 0 ;;
    toplevel)
      # self-contained-toplevel's header: the modules (@topmods=FILE.ml,...) compiled, each its .cmi by `ocamlc -c` on oi (oiobjinfo:
      # compiler-libs' Typemod writes it, the .cmi the test's programs read with Cmi_format) and its Lambda by the typer; the `ocaml`
      # script action (@topscript=FILE.ml:ARG,..., `ocaml with ocamlcommon`) an oi run of the script over compiler-libs (DECISION 528-7
      # (a)); the link of @topall=FILE,... (a .cmo the module's unit, a .ml typed in order, the last the test's own, D/U.ae) with
      # ocamlcommon, ocamlbytecomp and ocamltoplevel: the units its dumps require. The run's OCAMLLIB is D/_stdlib (header.awk's), the
      # standard library's .cmi files made on oi
      why=$(objinfo_build) || { echo "${why:-objinfo: the build failed}"; return 1; }
      why=$(toplevel_build) || { echo "${why:-toplevel: the build failed}"; return 1; }
      for f in $(echo "$copy" | tr ',' ' '); do cp -r "$src/$f" "$d/"; done
      ln -sfn "$OIOBJ/stdlib" "$d/_stdlib"
      local lib=${LIB_NATIVE:-$LIB} b B sf sa own=""
      mkdir -p "$d/_tool"; cp "$root/test/ocaml/objinfo/oiobjinfo.ml" "$d/_tool/"
      why=$(oi_dump "$d/_tool" oiobjinfo "" complib) || { echo "toplevel: oiobjinfo: $why"; return 1; }
      for f in $(env_val "$env" @topmods | tr ',' ' '); do
        b=${f%.ml}; B=$(echo "${b:0:1}" | tr a-z A-Z)${b:1}
        # shellcheck disable=SC2046
        (cd "$d" && limited_cpu "$TIMEOUT" "$(oi_wall)" "$EXE" run "$lib" $(inc_units complib "$d/_tool/Oiobjinfo.ae") _tool/Oiobjinfo.ae -- -c -nostdlib -I _stdlib "$f" -objinfo) > "$d/ocamlc-$b.log" 2>&1 \
          || { echo "toplevel: ocamlc -c $f on oi: $(cat "$d/ocamlc-$b.log" "$d/ocamlc.out" 2>/dev/null | head -c 200 | tr '\n\t' '  ')"; return 1; }
        (cd "$d" && typer_ns lambda --simplify --stdlib "$(native_dir)" --include "$d" --cmi-out "$b.cmi.ae" --file "$f" "$f" > "$B.ae" 2> "typer-$b.err") \
          || { echo "dump: typer $f: $(typer_err_text "$d/typer-$b.err")"; return 1; }
      done
      sf=$(env_val "$env" @topscript); sa=${sf#*:}; sf=${sf%%:*}; b=${sf%.ml}
      if [ -n "$sf" ]; then
        why=$(oi_dump "$d" "$b" "" complib) || { echo "toplevel: the ocaml script $sf: $why"; return 1; }
        B=$(echo "${b:0:1}" | tr a-z A-Z)${b:1}
        # shellcheck disable=SC2046
        (cd "$d" && limited_cpu "$TIMEOUT" "$(oi_wall)" "$EXE" run "$lib" $(inc_units complib "$d/$B.ae") "$B.ae" -- $(echo "$sa" | tr ',' ' ')) > "$d/script-$b.log" 2>&1 \
          || { echo "toplevel: the ocaml script $sf on oi: $(head -c 200 "$d/script-$b.log" | tr '\n\t' '  ')"; return 1; }
        mv "$d/$B.ae" "$d/$B.script.ae"
      fi
      local all last; all=$(env_val "$env" @topall | tr ',' ' '); last=${all##* }
      [ "$last" = "$base.ml" ] || { echo "toplevel: the link's last unit $last is not the test's"; return 1; }
      for f in $all; do
        b=${f%.*}; B=$(echo "${b:0:1}" | tr a-z A-Z)${b:1}
        case $f in
          *.cmo) [ -f "$d/$B.ae" ] || { echo "toplevel: $f was not compiled"; return 1; }; own="$own $d/$B.ae" ;;
          "$last") (cd "$d" && typer_ns lambda --simplify --stdlib "$(native_dir)" --include "$d:$COMPLIB:$TOPLIB/src" --file "$f" "$f" > "$u.ae" 2> "typer-$b.err") \
                     || { echo "dump: typer $f: $(typer_err_text "$d/typer-$b.err")"; return 1; } ;;
          *.ml) (cd "$d" && typer_ns lambda --simplify --stdlib "$(native_dir)" --include "$d" --cmi-out "$b.cmi.ae" --file "$f" "$f" > "$B.ae" 2> "typer-$b.err") \
                  || { echo "dump: typer $f: $(typer_err_text "$d/typer-$b.err")"; return 1; }; own="$own $d/$B.ae" ;;
          *) echo "toplevel: the link's unit $f"; return 1 ;;
        esac
      done
      local tl; tl=$(toplib_need "$d/$u.ae")
      # shellcheck disable=SC2086
      { complib_need "$d/$u.ae" $tl; echo "$tl"; printf '%s\n' $own; } | grep . > "$d/tool.units"
      return 0 ;;
    dumpobj)
      # (queue 532) tool-dumpobj's header (header.awk's dumpobj mode): ocamlc on oi builds the test's program, `ocamlc -nostdlib -I
      # _stdlib FLAGS -o TEST.byte TEST.ml` (@bcflags=FLAG,...), then the row's program is tools/dumpobj on oi (its arguments the
      # run hook's, header.awk's)
      why=$(objinfo_build) || { echo "${why:-objinfo: the build failed}"; return 1; }
      why=$(bytecomp_build) || { echo "${why:-bytecomp: the build failed}"; return 1; }
      bc_stdlib "$d"
      # shellcheck disable=SC2046
      bc_ocamlc "$d" -nostdlib -I _stdlib $(env_val "$env" @bcflags | tr ',' ' ') -o "$base.byte" "$base.ml" \
        || { echo "dumpobj: ocamlc on oi: $(head -c 200 "$d/compilers.out" | tr '\n\t' '  ')"; return 1; }
      cp "$BCLIB/src/Dumpobj.ae" "$d/$u.ae"; cp "$BCLIB/dumpobj.units" "$d/tool.units"
      return 0 ;;
    cmo)
      # (queue 532) a compile-only test of a unit's .cmo (header.awk's objinfo mode, program = "U.cmo"): the copies (@cmocopy=SRC:DST,...),
      # then `ocamlc -nostdlib -I _stdlib FLAGS -c FILES` on oi (@bcflags, @bcmods), its messages judged by tool_output; the row's program
      # oiobjinfo printing the .cmo (no file to compile; its arguments header.awk's)
      why=$(objinfo_build) || { echo "${why:-objinfo: the build failed}"; return 1; }
      why=$(bytecomp_build) || { echo "${why:-bytecomp: the build failed}"; return 1; }
      for f in $(echo "$copy" | tr ',' ' '); do cp -r "$src/$f" "$d/"; done
      for f in $(env_val "$env" @cmocopy | tr ',' ' '); do cp "$d/${f%%:*}" "$d/${f#*:}"; done
      bc_stdlib "$d"
      # shellcheck disable=SC2046
      bc_ocamlc "$d" -nostdlib -I _stdlib $(env_val "$env" @bcflags | tr ',' ' ') -c $(env_val "$env" @bcmods | tr ',' ' ') || true
      mkdir -p "$d/_tool"; cp "$root/test/ocaml/objinfo/oiobjinfo.ml" "$d/_tool/"
      if [ "$level" = o2j ]; then
        # (burst 2026-11-23, 528-8 (a): the compiled level's dump, as objinfo's)
        o2j_dump_file "$d/_tool" oiobjinfo "" complib
        grep -q '^(ocaml/error' "$d/_tool/Oiobjinfo.ae" && { echo "cmo: oiobjinfo: $(head -c 200 "$d/_tool/Oiobjinfo.ae" | tr '\n\t"\\' '    ')"; return 1; }
      else
        why=$(oi_dump "$d/_tool" oiobjinfo "" complib) || { echo "cmo: oiobjinfo: $why"; return 1; }
      fi
      mv "$d/_tool/Oiobjinfo.ae" "$d/$u.ae"
      return 0 ;;
    *) echo "tool: $name is not a tool of bin/oi"; return 1 ;;
  esac
}

# tool_output NAME ID D OUT: the tool's side output judged as ocamltest judges it, appended to the row's output OUT when it differs, so
# the row fails; objinfo: the compiler's output (D/ocamlc.out) against TEST.compilers.reference (check-ocamlc.byte-output; none: no output)
tool_output() {
  local name=$1 id=$2 d=$3 out=$4 ref
  case $name in
    objinfo)
      ref=$TESTS/$id.compilers.reference
      if [ -f "$ref" ]; then cmp -s "$ref" "$d/ocamlc.out" || { echo "oi: the compiler's output differs from $(basename "$ref"):"; cat "$d/ocamlc.out" 2>/dev/null; } >> "$out"
      elif [ -s "$d/ocamlc.out" ]; then { echo "oi: the compiler's output (no $(basename "$id").compilers.reference):"; cat "$d/ocamlc.out"; } >> "$out"; fi ;;
    cmo)
      # (queue 532) ocamlc on oi's messages (D/compilers.out, bc_ocamlc's) as check-ocamlc.byte-output judges them
      ref=$TESTS/$id.compilers.reference
      if [ -f "$ref" ]; then cmp -s "$ref" "$d/compilers.out" || { echo "oi: the compiler's output differs from $(basename "$ref"):"; cat "$d/compilers.out" 2>/dev/null; } >> "$out"
      elif [ -s "$d/compilers.out" ]; then { echo "oi: the compiler's output (no $(basename "$id").compilers.reference):"; cat "$d/compilers.out"; } >> "$out"; fi ;;
    ocamltex)
      # (queue 529) ocamltest's script action writes the script's output and errors into the test's output file after ocamltex's own
      # (-o TEST.output, check-program-output's against TEST.reference): the row's output is TEST.output, then the run's own (none on success)
      local base; base=$(basename "$id")
      mv "$out" "$out.tool"
      if [ -f "$d/$base.output" ]; then cp "$d/$base.output" "$out"; else : > "$out"; fi
      cat "$out.tool" >> "$out" ;;
  esac
  return 0
}
# runscript_of ENV: the row's script and program name (header.awk's complete-exe mode, @runscript=FILE:NAME; queue 528), else nothing.
# The runner writes ./NAME as its program (prog_script) and runs `sh DIR/FILE` (DIR the test's source directory) in the run directory
# in the program's place, the script's output and status the row's (ocamltest's run of program = "sh ${test_source_directory}/FILE")
runscript_of() { local kv; for kv in $1; do case $kv in @runscript=*) echo "${kv#@runscript=}" ;; esac; done; }
export -f tool_of objinfo_build oi_tool_prog tool_output runscript_of

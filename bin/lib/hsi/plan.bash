# shellcheck shell=bash
# bin/hsi check's plan and each run's inputs (queue 732, doc/core/SPEC.md §27.13, CR11-H21 (a)): one code for its two users,
# bin/lib/hsi/check (each program on hsi) and the core's bin/lib/core/haskell-run (`bin/core-kernel haskell --run`: each program
# on the core's evaluator and on hsi in one driver), so that both run a program with the same arguments, stdin and C stubs.
# Moved here from bin/lib/hsi/check as it was (its plan loop, the parts of its `one` that read a program's flags, foreign stubs,
# C, Cmm, assembly, RTS, stdin and arguments, and its wall_cap, cpu_limit, own_ref and ignore_stdout); check calls them where
# the code stood. Sourced with root set, after bin/lib/hsi/records.bash and boot-stdin.bash (nofib_programs, nofib_main,
# nofib_src_deps, nofib_c_srcs, boot_stdin_name and boot_stdin_put).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

# hsi_c_hash: C's builder's hash (arbace/c, and cnodes.ae with its glue, proof-cures-1230), which c.ok holds so that a program's C node program is rebuilt when C's builder
# changes (837's review); its two users set c_hash from it, bin/lib/hsi/check and haskell-run's hs_env (H42's fix round, F1:
# merge dbc67951f left haskell-run without one, so its empty c_hash equalled the missing c.ok and no program's C was built)
hsi_c_hash() { (cd "$root" && find arbace/c test/haskell/eval/cnodes.ae test/haskell/hsi/c -type f | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-16); }

# hsi_plan_add ID SRC MAIN FLAGS RUN-OPTS NAME STDIN KIND: one row of the plan, into $plan (the caller's)
hsi_plan_add() { printf '%s\037%s\037%s\037%s\037%s\037%s\037%s\037%s\n' "$@" >> "$plan"; }

# hsi_plan_corpus CORPUS PLAN WORK: the corpus's programs as rows of PLAN (ID SRC MAIN FLAGS RUN-OPTS NAME STDIN KIND, separated
# by U+001F, "-" for none); WORK holds the testsuite's fetch log and plan notes. Status 1 when the testsuite or nofib cannot be fetched, 2
# for a corpus that is none of samples, synthetic, testsuite-core, nofib
hsi_plan_corpus() {
  local c=$1 plan=$2 work=$3 d f n a tests dirs id dir kind main flags ropts exit name sin s rel p mk fo pa hc deps dpk cf bsin args hcf
  case $c in
    samples|synthetic)
      d=$root/test/haskell/eval/$c
      for f in "$d"/*.hs; do
        n=$(basename "$f" .hs) a=-
        [ -f "$d/$n.args" ] && a=$(cat "$d/$n.args")
        hsi_plan_add "$c/$n" "$d" "$n.hs" - "$a" "$n" "$([ -f "$d/$n.stdin" ] && echo "$n.stdin" || echo -)" plain
      done ;;
    testsuite-core)
      tests=$root/.tmp/hsi/ghc-9.14.1/testsuite/tests
      "$root/bin/hsi" pins --fetch testsuite > "$work/fetch.log" 2>&1 || { cat "$work/fetch.log" >&2; return 1; }
      ae() { ARBACE_PATH=$root "$("$root/bin/hsi" exe)" "$@"; }
      dirs=$(ae -e "(println (apply str (interpose \",\" (get-in (some #(when (= :testsuite-core (:id %)) %) (:corpora (read-string (slurp \"$root/test/haskell/eval-corpora.edn\")))) [:where :dirs]))))")
      ae "$root/test/haskell/eval/run_plan.ae" "$root/test/haskell/eval/testsuite-run.edn" "$tests" "$dirs" 2> "$work/plan.notes" |
      while IFS=$'\t' read -r id dir kind main flags ropts exit name; do
        sin=-; [ -f "$tests/$dir/$name.stdin" ] && sin=$name.stdin
        hsi_plan_add "$id" "$tests/$dir" "$main" "$flags" "$ropts" "$name" "$sin" "$kind"
      done ;;
    nofib)
      # (its pinned tree fetched as the testsuite's: absent, the corpus planned no program)
      "$root/bin/hsi" pins --fetch nofib > "$work/fetch-nofib.log" 2>&1 || { cat "$work/fetch-nofib.log" >&2; return 1; }
      # nofib's programs as record-ref plans them (the Makefile's FAST_OPTS, PROG_ARGS, SRC_HC_OPTS, SRC_DEPS; HE5)
      for s in imaginary spectral real shootout gc parallel smp; do
        for rel in $(nofib_programs "$root/.tmp/hsi/nofib/$s"); do
          p=$root/.tmp/hsi/nofib/$s/$rel/; n=$(basename "$rel"); mk=$p/Makefile
          main=$(nofib_main "${p%/}" "$n")
          fo=$(sed -n 's/^FAST_OPTS *= *//p' "$mk" | head -1)
          pa=$(sed -n 's/^PROG_ARGS *+\{0,1\}= *//p' "$mk" | tr '\n' ' ')
          hc=$(sed -n 's/^SRC_HC_OPTS *+\{0,1\}= *//p' "$mk" | tr '\n' ' ')
          deps=$(nofib_src_deps "$mk")
          for dpk in $deps; do hc="$hc -package $dpk"; done
          # the C nofib's make links with the program (C_SRCS: SRCS' .c and .S, the Makefile's SRCS when it sets it, less
          # EXCLUDED_SRCS; HES86 (a): record-ref's plan, nofib_c_srcs in bin/lib/hsi/records.bash; HES64 (a) took every .c)
          for cf in $(nofib_c_srcs "${p%/}"); do hc="$hc $cf"; done
          sin=-; for f in "$n.faststdin" "$n.stdin"; do [ -f "$p/$f" ] && { sin=$f; break; }; done
          # HES102: the input its boot.sh makes (test/haskell/eval/boot.edn's :stdin), copied into the run's directory
          [ "$sin" != - ] || { bsin=$(boot_stdin_name "nofib/$s/$rel"); [ -z "$bsin" ] || sin=$bsin; }
          args=$(echo "$pa ${fo:-}" | xargs)
          hcf=$(echo "$hc" | xargs)
          hsi_plan_add "nofib/$s/$rel" "${p%/}" "$main" "${hcf:--}" "${args:--}" "$n" "$sin" nofib
        done
      done ;;
    *) echo "hsi check: no corpus $c" >&2; return 2 ;;
  esac
}

# hsi_skipped ID DIVS: success when DIVS (test/haskell/divergences.edn) puts the program in the class :skipped (all.T skips it):
# it is not run, nor dumped (review 189, L8)
hsi_skipped() { grep -qF "\"$1\"" <<< "$(awk '/^ *\{:id :skipped/ {s=1; next} /^ *\{:id :/ {s=0} s' "$2")"; }

# hsi_cpu_caps: test/haskell/cpu-caps.tsv as HSI_CPU_CAPS's words, ID=SECONDS (HES97 (a): a program's own CPU limit, cpu_limit's)
hsi_cpu_caps() { awk -F'\t' '!/^#/ && NF >= 2 {printf "%s=%s ", $1, $2}' "$root/test/haskell/cpu-caps.tsv"; }

# The run's inputs (bin/lib/hsi/check's one, the core's hs_one): each reads and sets its caller's locals, as one's own code did
# before queue 732 moved it here. A function that returns 1 has written the program's result line into $res.

# hsi_run_flags: FLAGS read into fl (the dump's), cfiles, cflags, cmmfiles, asmfiles, hsf and optc (the caller's, declared)
hsi_run_flags() {
  local f; if [ "$flags" != - ]; then for f in $flags; do
    # -optcX: X for the C compiler, a lone -D, -I or -U joined to the next one's (-optc-D -optcFOO is -DFOO)
    if [[ $f == -optc* ]]; then
      f=${f#-optc}
      if [ -n "$optc" ]; then cflags+=("$optc$f"); optc=""; continue; fi
      case $f in -D|-I|-U) optc=$f ;; -D*|-I*|-U*) cflags+=("$f") ;; esac
      continue
    fi
    case $f in *.c) cfiles+=("$f") ;; *.o) [ -f "$src/${f%.o}.c" ] && cfiles+=("${f%.o}.c") ;; *.cmm) cmmfiles+=("$f") ;; *.s) asmfiles+=("$f") ;; *.S|*.h|*.cpp|*.cc) ;; *.hs|*.lhs) hsf+=("$f") ;; -I*|-D*|-U*) fl+=("$f"); cflags+=("$f") ;; *) fl+=("$f") ;; esac; done; fi
  return 0
}

# hsi_run_stubs: the program's foreign stubs into $prog/stubs (once: stubs.ok) from the source of its STG; status 1 (the result
# :unrecorded) when it needs stubs the pack does not hold
hsi_run_stubs() {
  # the modules' foreign stubs (HES60 (a)): a program whose Haskell exports a function or imports a wrapper gets the C
  # GHC writes for them (bin/hsi stubs-build's stubprobe --stubs, live: made with the dump and recorded with it in
  # haskell-stg-progs, ID/stubs/), compiled by ci with its own C
  if [ ! -f "$prog/stubs.ok" ]; then
    rm -rf "$prog/stubs"
    if (cd "$src" && grep -qE 'foreign +export|"wrapper"|foreign +import +capi' "$main" $( [ "$kind" != plain ] && [ "$kind" != compile_and_run ] && find . -name '*.hs' -o -name '*.lhs' ) 2> "$prog/stubs.grep"); then
      # queue 364 (report 346's item 5): a program the native front end compiled takes the stubs it wrote beside its STG
      # (front/out/stubs/NAME/FILE_stub.{h,c}, typecheck.ae's foreign stubs: GHC's text byte for byte), not GHC's
      if [ "${srcs#:stg :native}" != "$srcs" ]; then
        if [ -n "$(ls "$work/front/out/stubs/$ob" 2>"$TMPDIR/hsi-stubs.err")" ]; then cp -r "$work/front/out/stubs/$ob" "$prog/stubs"
        else mkdir -p "$prog/stubs"; touch "$prog/stubs/NONE"; fi
      elif [ -n "$live" ]; then
        # the probe built first: a failed build is the recording's failure, never a program without stubs (NONE)
        local sp; sp=$("$root/bin/hsi" stubs-build) && [ -x "$sp" ] || { echo "hsi check: stubs-build failed for $id" >&2; exit 1; }
        (cd "$src" && timeout 300 "$sp" --stubs "$libdir" "$prog/stubs" -$opt ${fl[@]+"${fl[@]}"} -outputdir "$prog/stubobj" -- "$main") > "$prog/stubs.log" 2>&1 || true
        rm -rf "$prog/stubobj"
        # GHC wrote none (a capi import of a function, no wrapper): recorded as such, so the records' run knows it
        [ -n "$(ls "$prog/stubs" 2>"$TMPDIR/hsi-stubs.err")" ] || { mkdir -p "$prog/stubs"; touch "$prog/stubs/NONE"; }
      elif [ -d "$progs_pack/$id/stubs" ]; then cp -r "$progs_pack/$id/stubs" "$prog/stubs"
      else
        echo "{:id \"$id\" :result :unrecorded :error \"UNRECORDED: its foreign stubs are not in haskell-stg-progs (bin/hsi check --live --dump-only --record-progs)\"}" > "$res"; return 1
      fi
    fi
    touch "$prog/stubs.ok"
  fi
  return 0
}

# hsi_run_native: the program's C (its own and its stubs'), Cmm and assembly built and given to the run (la's --c, --c-main, --cmm,
# --cmm-main, --asm); status 1 when one does not build (its result :hsi)
hsi_run_native() {
  local sf; for sf in "$prog"/stubs/*_stub.c; do [ -f "$sf" ] && cfiles+=("$sf"); done
  # a wrapper's stub whose parameters hold the x86-64 adjustor's original_return_addr: its name and that parameter's
  # index (the stable pointer's 0), for hsi's createAdjustor (NODES.adjust, read beside the node program)
  if [ -d "$prog/stubs" ] && [ ! -f "$prog/c.ok" ]; then
    cat "$prog"/stubs/*_stub.c 2> "$prog/adjust.err" | awk '/the_stableptr.*original_return_addr/ {
      h = $0; sub(/\(.*/, "", h); n = split(h, w, /[ \t*]+/); name = w[n]
      p = $0; sub(/^[^(]*\(/, "", p); sub(/\).*/, "", p); k = split(p, ps, ",")
      for (i = 1; i <= k; i++) if (ps[i] ~ /original_return_addr/) print name, i - 1 }' > "$prog/c.nodes.adjust" || true
  fi
  # the stubs' headers, and a capi stub's #include of the test's own header (its directory)
  [ -d "$prog/stubs" ] && cflags+=(-I"$prog/stubs" -I"$src")
  if [ ${#cfiles[@]} -gt 0 ]; then
    # (837's review: c.ok holds arbace/c's hash, c_hash, so a program's C node program is rebuilt when C's builder changes)
    if [ -z "${c_hash:-}" ] || [ "$(cat "$prog/c.ok" 2>/dev/null)" != "$c_hash" ]; then
      # the C functions the Haskell calls: those musl defines linked too (cnodes --refs)
      grep -oh '(ffi (static "[^"]*"' "$stg"/*.ae 2> "$prog/refs.err" | sed 's/.*"\([^"]*\)"$/\1/' | sort -u > "$prog/c.refs" || true
      if ! (cd "$src" && "$root/bin/hsi" cnodes "$prog/c.nodes" --refs "$prog/c.refs" ${cflags[@]+"${cflags[@]}"} -I"$rtsinc" "${cfiles[@]}") > "$prog/c.log" 2>&1; then
        local e; e=$(grep -v '^==\|^Reflection\|^$' "$prog/c.log" | tail -n 1 | cut -c1-160 | sed 's/\\/\\\\/g; s/"/\\"/g')
        echo "{:id \"$id\" :result :hsi :status 3 :message \"hsi: ci: $e\" :reason :c-build :dump $td :run 0}" > "$res"; return 1
      fi
      echo "${c_hash:-}" > "$prog/c.ok"
    fi
    la+=(--c "$prog/c.nodes")
    # a -no-hs-main program: its C's main is the entry (hsi run --c-main)
    [[ " $flags " == *" -no-hs-main "* ]] && la+=(--c-main)
  fi
  # the test's own Cmm (queue 332, HES67's design): its .cmm files read into Cmm forms by arbace.repr.haskell.cmm (bin/hsi cmm, the
  # flags' -D), kept by the files', the reader's and its headers' digests, loaded by hsi run --cmm
  if [ ${#cmmfiles[@]} -gt 0 ]; then
    local ck; ck=$( { (cd "$src" && sha256sum "${cmmfiles[@]}"); printf '%s\n' ${cflags[@]+"${cflags[@]}"}
                      sha256sum "$root/arbace/repr/haskell/cmm.ae" "$root"/test/haskell/eval/cmm/*.h; } | sha256sum | cut -c1-64)
    if [ ! -f "$prog/cmm.key" ] || [ "$(cat "$prog/cmm.key")" != "$ck" ]; then
      rm -f "$prog/cmm.key"
      if ! (cd "$src" && "$root/bin/hsi" cmm "$prog/cmm.ae" $(printf '%s\n' ${cflags[@]+"${cflags[@]}"} | grep '^-D' || true) "${cmmfiles[@]}") > "$prog/cmm.log" 2>&1; then
        local e; e=$(grep -m1 '^cmm: ' "$prog/cmm.log" | cut -c1-160 | sed 's/\\/\\\\/g; s/"/\\"/g')
        echo "{:id \"$id\" :result :hsi :status 3 :message \"hsi: ${e:-cmm: the reader failed}\" :reason :cmm-read :dump $td :run 0}" > "$res"; return 1
      fi
      echo "$ck" > "$prog/cmm.key"
    fi
    la+=(--cmm "$prog/cmm.ae")
    [ -z "$cmm_main" ] || la+=(--cmm-main)
  fi
  # the test's own x86-64 assembly (all.T's extra_hc_opts of a .s under arch('x86_64'): CallConv): each file assembled by
  # Arbace's object assembler (bin/repr-asm object, AX4) into an ELF64 object, kept by the file's, repr/asm's and the
  # assembler's digests, loaded by hsi run --asm, its procedures run on x86i (go/arbace/x86i) as the primcalls name them
  if [ ${#asmfiles[@]} -gt 0 ]; then
    local af ak an=0
    for af in "${asmfiles[@]}"; do
      an=$((an + 1))
      ak=$( { (cd "$src" && sha256sum "$af"); find "$root/arbace/asm" "$root/arbace/repr/asm" "$root/arbace/repr/asm.ae" -name '*.ae' | LC_ALL=C sort | xargs sha256sum; } | sha256sum | cut -c1-64)
      if [ ! -f "$prog/asm-$an.key" ] || [ "$(cat "$prog/asm-$an.key")" != "$ak" ]; then
        rm -f "$prog/asm-$an.key"
        if ! "$root/bin/repr-asm" object "$src/$af" "$prog/asm-$an.o" > "$prog/asm-$an.log" 2>&1; then
          local e; e=$(grep -v '^==' "$prog/asm-$an.log" | tail -n 1 | cut -c1-160 | sed 's/\\/\\\\/g; s/"/\\"/g')
          echo "{:id \"$id\" :result :hsi :status 3 :message \"hsi: repr-asm: $e\" :reason :asm-build :dump $td :run 0}" > "$res"; return 1
        fi
        echo "$ak" > "$prog/asm-$an.key"
      fi
      la+=(--asm "$prog/asm-$an.o")
    done
  fi
  return 0
}

# hsi_run_rts: the RTS the program is linked with, la's --threaded and --with-rtsopts
hsi_run_rts() {
  local f
  # the RTS the program is linked with: -threaded's and -with-rtsopts' (the RTS's options and its usage text, rtsflags)
  if [ "$flags" != - ]; then for f in $flags; do
    case $f in -threaded) la+=(--threaded) ;; -with-rtsopts=*) la+=(--with-rtsopts "${f#-with-rtsopts=}") ;; esac
  done; fi
  return 0
}

# hsi_run_io: the run's stdin (stdin, a file of $w) and arguments (ro) in its directory $w (a copy of the program's); status 1 when
# a made stdin cannot be made (its result :hsi, $w removed)
hsi_run_io() {
  # HES102: a stdin its boot.sh makes (boot-stdin.bash), made and copied in
  if [ "$sin" != - ] && [ ! -f "$w/$sin" ] && ! boot_stdin_put "$id" "$w"; then
    rm -rf "$w"; echo "{:id \"$id\" :result :hsi :status 3 :message \"hsi: boot: its stdin $sin not made (bin/hsi boot $id)\" :reason :boot :dump $td :run 0}" > "$res"; return 1
  fi
  : > "$w/.empty"
  stdin=.empty; [ "$sin" != - ] && stdin=$sin
  ro=""; [ "$ropts" != - ] && ro=${ropts//\/dev\/null/.empty}
  [[ $ro == *"<"* ]] && stdin=.empty
  return 0
}

# wall_cap CPU [LOAD NPROC]: the wall seconds a run with CPU seconds of CPU limit is given (smalls-1123, the VM's queue 541, finding 1):
# a backstop for a run that stops using the CPU, never the judge of a run that uses it. Three times the CPU limit on a host whose
# load is at most its cores, times the load per core (rounded up) on a loaded one, where a run gets a share of a core (the VM: load
# 35-43 on 8 cores, hsi at 20-25 % of a core, secretary killed at 1,530 s of wall with 321 s of CPU under the old fixed 3 times);
# LOAD and NPROC default to /proc/loadavg's first figure and nproc; HSI_WALL_FACTOR sets the factor
wall_cap() {
  local f=${HSI_WALL_FACTOR:-}
  [ -n "$f" ] || f=$(awk -v l="${2:-$(cut -d' ' -f1 /proc/loadavg)}" -v n="${3:-$(nproc)}" 'BEGIN {x = l / n; k = int(x); if (k < x) k++; if (k < 1) k = 1; print 3 * k}')
  echo $(($1 * f))
}

# cpu_limit ID: the program's CPU seconds, HSI_TIMEOUT or its cap (HSI_CPU_CAPS) when larger and the run is not profiled
cpu_limit() {
  local t=$HSI_TIMEOUT c
  if [ -z "${HSI_CPUPROFILE_DIR:-}" ]; then for c in $HSI_CPU_CAPS; do [ "${c%%=*}" = "$1" ] && [ "${c#*=}" -gt "$t" ] && t=${c#*=}; done; fi
  echo "$t"
}

# own_ref ID: "STATUS STDOUT-SHA STDERR-SHA" of the program's own verdict (test/haskell/own-verdicts.tsv: the expected status
# and the expected outputs shipped with the test, read from its directory), or nothing when it has none (the user's decision
# of 2026-11-07: a test's own verdict is a judge no toolchain made; the others are judged by GHC's recorded run). HSI_JUDGE=ref:
# every program by the record (the oracle's comparison of the two judges)
own_ref() {
  [ "${HSI_JUDGE:-}" != ref ] || return 0
  local id=$1 line ex so se d e
  line=$(awk -F'\t' -v i="$id" '$1 == i' "$root/test/haskell/own-verdicts.tsv")
  # HF10-P35 (a): a testsuite-core test GHC's record does not have yet (own-verdicts-pending.tsv): its shipped files compared
  # as the testsuite driver compares them (modify_lines' join: the last line's newline not compared), each given one
  local pending=""
  [ -n "$line" ] || { line=$(awk -F'\t' -v i="$id" '$1 == i' "$root/test/haskell/own-verdicts-pending.tsv"); pending=1; }
  [ -n "$line" ] || return 0
  IFS=$'\t' read -r _ ex so se <<< "$line"
  case $so in
    # queue 435: a testsuite or nofib program's reviewed golden file (test/haskell/eval/golden/ID.stdout, .stderr), at -O0 as
    # the samples' (bin/hsi golden reviews them, bin/hsi own-verdicts lists them when GHC's recorded -O0 run agrees)
    golden:*) [ -z "${sfx:-}" ] || return 0
      d=$root/test/haskell/eval/golden/$(dirname "$id"); so=${so#golden:}; se=${se#golden:} ;;
    *)
  case $id in
    testsuite/*) d=$root/.tmp/hsi/ghc-9.14.1/testsuite/tests/$(dirname "${id#testsuite/}") ;;
    nofib/*) d=$root/.tmp/hsi/nofib/${id#nofib/} ;;
    # queue 325g, DECISION 2 (a): Arbace's samples and the synthetic corpus by their reviewed golden files (NAME.stdout,
    # NAME.stderr, NAME.exit beside the program; the synthetic corpus's written by gen.ae), at -O0: at -O1 GHC's optimiser's
    # choices are -O1's record's (five synthetic programs print otherwise at -O1, ref-ghc914-O1.edn)
    samples/*|synthetic/*) [ -z "${sfx:-}" ] || return 0; d=$root/test/haskell/eval/${id%%/*} ;;
    *) return 0 ;;
  esac ;;
  esac
  e=$(printf '' | sha256sum | cut -c1-64)
  # D435-2 (a): "ignore", all.T's ignore_stdout: no digest, the check does not compare the stdout (ign). D-HSJ-2 (a): boot:NAME, the
  # digest test/haskell/eval/boot.edn keeps of the output the program's boot.sh makes (Arbace made it: bin/hsi boot)
  local sod=""
  case $so in
    ignore) sod=ignore ;;
    boot:*) sod=$(grep -F " \"$id\" {" "$root/test/haskell/eval/boot.edn" | sed -n 's/.* :stdout "\([0-9a-f]*\)".*/\1/p'); [ -n "$sod" ] || return 0 ;;
  esac
  if [ -n "$pending" ]; then
    # (an expected stdout of "-": none shipped, an empty one, as for stderr; gate B1's unpack_sums_3)
    echo "$ex $(if [ "$so" = - ]; then echo "$e"; elif [ -n "$sod" ]; then echo "$sod"; else awk 1 "$d/$so" | sha256sum | cut -c1-64; fi) $(if [ "$se" = - ]; then echo "$e"; else awk 1 "$d/$se" | sha256sum | cut -c1-64; fi) pending"
  else
    echo "$ex $(if [ "$so" = - ]; then echo "$e"; elif [ -n "$sod" ]; then echo "$sod"; else sha256sum < "$d/$so" | cut -c1-64; fi) $(if [ "$se" = - ]; then echo "$e"; else sha256sum < "$d/$se" | cut -c1-64; fi)"
  fi
}

# ignore_stdout ID: success when all.T gives the test ignore_stdout unconditionally (HES90): the testsuite driver does not
# compare its stdout, so neither does the judge (status and stderr still are); test/haskell/eval/testsuite-run.edn's
# :ignore-stdout, made by test/haskell/eval/allt.ae
ignore_stdout() {
  case $1 in testsuite/*) ;; *) return 1 ;; esac
  local id=${1#testsuite/} dir name
  dir=${id%/*}; name=${id##*/}
  local l
  l=$(grep -F ":dir \"$dir\", :name \"$name\"," "$root/test/haskell/eval/testsuite-run.edn") || return 1
  [[ $l == *':ignore-stdout true'* ]] # (no pipe into grep -q: its early exit is safe only while the line stays under one buffer)
}

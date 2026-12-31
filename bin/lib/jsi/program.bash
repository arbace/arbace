# jsi's single executable (doc/js/SPEC.md §14.1's JS9.5 row; JSS61 (b), queue 663): a JavaScript or TypeScript program built by
# js2g into one static executable with rt and the machine linked in. Sourced by bin/jsi with its root, which calls
# jsi_program_main ARGS...; corpora.bash, build.bash, tools.bash, check.bash and aot.bash sourced first.
#
#   program DIR [--out FILE]             DIR/program.edn's entry ({:entry "FILE" :goal :script|:module}, FILE below DIR/js/)
#                                        and the files of DIR/js/ (.js, .mjs, .ts, .mts, .json; TypeScript stripped to
#                                        JavaScript by jsi's strip, bin/repr-js strip, under its own name): the units the
#                                        entry reaches (a module's imports by relative specifiers) compiled by js2g (their
#                                        shapes, JS9.4), every file embedded, built by TamaGo's go into
#                                        .tmp/jsi/programs/NAME/NAME (or FILE); a program whose entry does not parse (or
#                                        that lower refuses) does not build. Its run: the entry on test262's host (`print`,
#                                        `$262`, setTimeout) with console.log, the program's output on stdout, an outcome
#                                        other than completed on stderr with status 1
#   program --bun DIR [--out FILE]       JS11.3: DIR's program on jsi's Bun host, Bun.serve and bun:sqlite linked in
#                                        (bin/lib/jsi/program-bun.bash, its header)
#   program --check [--record] [--work DIR]
#                                        the samples of test/js/programs/ (each DIR/want.out its stated output) built and
#                                        run, each run judged by its output and status 0 and by the AOT rule (no function of
#                                        a unit known at build entered on the machine: JSI_PROGRAM_AOT=1's counts), with the
#                                        negative controls of test/js/controls-programs.txt (other NAME: a sample's run
#                                        judged against another's want.out; build: the sample built, which must fail for
#                                        bad-js; missing-shape: built without shapes, the AOT rule failing it), against test/js/programs-results.edn (--record: written, from a run that
#                                        holds); JS11.3: and the Bun programs of test/js/bun-apps/ (:bun true), each by its
#                                        check, with the controls' modes bun-page-byte, bun-fresh-db, bun-external and
#                                        bun-missing-shape (program-bun.bash)
#
# The programs are built in the AOT module (.tmp/jsi/aot/mod, p/prog-NAME) with its Go cache; the work .tmp/jsi/programs/.
# Memory: js2g and a run under ulimit -v 4 GiB; a build about 1-2 GB. Out of every key: bin/lib/jsi/ is the crop's script
# library.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_program_usage() { sed -n '5,26p' "$root/bin/lib/jsi/program.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

jsi_program_dir=$root/.tmp/jsi/programs

# jsi_program_edn DIR KEY: a keyword's or a string's value of DIR/program.edn (its one map)
jsi_program_edn() {
  sed 's/;.*//' "$1/program.edn" | tr '\n' ' ' | sed -n "s/.*:$2  *[\":]\{0,1\}\([^\" }]*\).*/\1/p"
}

# jsi_program_build DIR OUT: DIR's program built into OUT; 1 when it does not build (the reason on stderr)
jsi_program_build() {
  local dir=$1 out=$2 name entry goal work f rel mode p js2gout
  dir=$(cd "$dir" && pwd); name=$(basename "$dir")
  entry=$(jsi_program_edn "$dir" entry); goal=$(jsi_program_edn "$dir" goal)
  [ -n "$entry" ] && [ -f "$dir/js/$entry" ] || { echo "jsi program: $name: no entry (program.edn's :entry, below js/)" >&2; return 1; }
  case $goal in script) mode=raw ;; module) mode=module ;; *) echo "jsi program: $name: :goal :script or :module" >&2; return 1 ;; esac
  work=$jsi_program_dir/$name
  jsi_work_clear "$work" || return 2; mkdir -p "$work/js"
  # the sources: JavaScript copied, TypeScript stripped (bin/repr-js strip: jsi's strip, printed as JavaScript)
  while IFS= read -r rel; do
    mkdir -p "$(dirname "$work/js/$rel")"
    case $rel in
      *.ts|*.mts) (ulimit -v 4194304; "$root/bin/repr-js" strip "$dir/js/$rel") > "$work/js/$rel" 2> "$work/strip.err" ||
                    { echo "jsi program: $name: the strip of js/$rel failed: $(head -2 "$work/strip.err" | tr '\n' ' ')" >&2; return 1; } ;;
      *) cp "$dir/js/$rel" "$work/js/$rel" ;;
    esac
  done < <(cd "$dir/js" && find . -type f \( -name '*.js' -o -name '*.mjs' -o -name '*.ts' -o -name '*.mts' -o -name '*.json' \) | sed 's|^\./||' | LC_ALL=C sort)
  printf 'program:%s\t%s\t%s\t-\n' "$name" "$mode" "$work/js/$entry" > "$work/list.tsv"
  p=$jsi_aot_dir/mod/p/prog-$name
  rm -rf "$p"; mkdir -p "$p/units" "$p/main"
  js2gout=$( (ulimit -v 4194304; "$(jsi_exe)" js2g --no-harness --pkg units --root "$work" --pkg-ops "${JSI_AOT_PKG_OPS:-12000}" \
               --import "arbace/p/prog-$name/units" ${JSI_PROGRAM_NO_SHAPES:+--no-shapes} "$work/list.tsv" "$p/units") ) ||
    { echo "jsi program: $name: js2g failed" >&2; return 1; }
  # the entry's unit: none when the front end rejects its text (or lower refuses it)
  printf '%s\n' "$js2gout" | awk -F'\t' -v e="js/$entry" '$2 == e { f = 1 } END { exit !f }' ||
    { echo "jsi program: $name: js/$entry has no unit (it does not parse, or lower refuses it): not built" >&2; rm -rf "$p"; return 1; }
  # the main: the sources embedded (go:embed, their bytes as built), by their path /js/REL, the entry and its goal
  cp -r "$work/js" "$p/main/js"
  { printf 'package main\n\nimport (\n\t"embed"\n\t"io/fs"\n\n\t"arbace/aotjsi"\n\n\t_ "arbace/p/prog-%s/units"\n)\n\n' "$name"
    printf '//go:embed js\nvar files embed.FS\n\nfunc main() {\n\tsources := map[string]string{}\n'
    printf '\tfs.WalkDir(files, "js", func(p string, d fs.DirEntry, err error) error {\n'
    printf '\t\tif err == nil && !d.IsDir() {\n\t\t\tb, _ := files.ReadFile(p)\n\t\t\tsources["/"+p] = string(b)\n\t\t}\n\t\treturn nil\n\t})\n'
    printf '\taotjsi.ProgramMain(sources, "/js/%s", %s)\n}\n' "$entry" "$([ "$goal" = module ] && echo true || echo false)"
  } > "$p/main/main.go"
  jsi_aot_go build -p "${JSI_AOT_P:-4}" -trimpath -buildvcs=false -o "$out" "./p/prog-$name/main" > "$work/build.log" 2>&1 ||
    { echo "jsi program: $name: the build failed: $(head -3 "$work/build.log" | tr '\n' ' ')" >&2; return 1; }
  rm -rf "$p"
}

# jsi_program_run PROG DIR: the sample's run judged against DIR/want.out: pass, or fail with the reason
jsi_program_run() {
  local prog=$1 dir=$2 got st err
  err=$jsi_program_dir/run.err
  got=$( (ulimit -v 4194304; JSI_PROGRAM_AOT=1 "$prog") 2> "$err") && st=0 || st=$?
  local sta; sta=$(sed -n 's/^jsi aot: interp-static \([0-9]*\) .*/\1/p' "$err")
  if [ "$got" != "$(cat "$dir/want.out")" ]; then
    printf 'fail\tgot %s\n' "$(printf '%s' "$got" | tr '\n\t' '| ' | cut -c1-120)"
  elif [ $st != 0 ]; then printf 'fail\tstatus %s: %s\n' "$st" "$(head -1 "$err" | cut -c1-100)"
  elif [ "${sta:-x}" != 0 ]; then printf 'fail\tinterpreted: %s functions of %s\n' "${sta:-?}" "$(sed -n 's/^jsi aot: .* unit \(.*\)/\1/p' "$err")"
  else printf 'pass\t\n'; fi
}

jsi_program_check() {
  local record=0 work=$jsi_program_dir/check d n t0 got want held bad=0 rows id subj mode arg
  while [ $# -gt 0 ]; do
    case $1 in
      --check) ;;
      --record) record=1 ;;
      --work) work=$2; shift ;;
      *) jsi_program_usage ;;
    esac
    shift
  done
  t0=$(date -u +%s)
  jsi_aot_module || return 1
  jsi_work_clear "$work" || return 2; mkdir -p "$work"
  : > "$work/rows.tsv"
  for d in "$root"/test/js/programs/*/; do
    n=$(basename "$d")
    [ -f "$d/want.out" ] || continue
    if jsi_program_build "$d" "$work/$n.prog" 2> "$work/$n.build"; then
      printf '%s\t%s\n' "$n" "$(jsi_program_run "$work/$n.prog" "$d")" >> "$work/rows.tsv"
    else printf '%s\tfail\tdid not build: %s\n' "$n" "$(head -1 "$work/$n.build" | cut -c1-100)" >> "$work/rows.tsv"; fi
  done
  # the Bun programs (JS11.3, program-bun.bash): test/js/bun-apps/NAME whose program.edn has :bun true, each judged by its check
  for d in "$root"/test/js/bun-apps/*/; do
    n=$(basename "$d")
    [ -f "$d/program.edn" ] && [ "$(jsi_program_edn "$d" bun)" = true ] || continue
    if jsi_pbun_build "$d" "$work/$n.prog" 2> "$work/$n.build"; then
      printf '%s\t%s\n' "$n" "$(jsi_pbun_run "$work/$n.prog" "${d%/}" "$work/runs/$n")" >> "$work/rows.tsv"
    else printf '%s\tfail\tdid not build: %s\n' "$n" "$(head -1 "$work/$n.build" | cut -c1-100)" >> "$work/rows.tsv"; fi
  done
  # the controls: other NAME (the subject's run against NAME's want.out), build (the subject built: bad-js must not build)
  : > "$work/controls.tsv"
  while read -r id subj mode arg <&3; do
    want=pass; case $id in _control/*) want=fail ;; esac
    case $mode in
      self) [ -x "$work/$subj.prog" ] && got=$(jsi_program_run "$work/$subj.prog" "$root/test/js/programs/$subj") || got=$(printf 'fail\tnot built') ;;
      other) [ -x "$work/$subj.prog" ] && got=$(jsi_program_run "$work/$subj.prog" "$root/test/js/programs/$arg") || got=$(printf 'fail\tnot built') ;;
      missing-shape) if JSI_PROGRAM_NO_SHAPES=1 jsi_program_build "$root/test/js/programs/$subj" "$work/ctl-$subj-ms.prog" 2> "$work/ctl-$subj-ms.build"; then
                       got=$(jsi_program_run "$work/ctl-$subj-ms.prog" "$root/test/js/programs/$subj")
                     else got=$(printf 'fail\tnot built'); fi ;;
      build) if jsi_program_build "$root/test/js/programs/$subj" "$work/ctl-$subj.prog" 2> "$work/ctl-$subj.build"; then got=$(printf 'pass\tbuilt')
             else got=$(printf 'fail\t%s' "$(head -1 "$work/ctl-$subj.build" | cut -c1-100)"); fi ;;
      bun-page-byte|bun-fresh-db|bun-external)
        [ -x "$work/$subj.prog" ] && got=$(jsi_pbun_run "$work/$subj.prog" "$root/test/js/bun-apps/$subj" "$work/runs/$id" "$mode") || got=$(printf 'fail\tnot built') ;;
      bun-missing-shape) if JSI_PROGRAM_NO_SHAPES=1 jsi_pbun_build "$root/test/js/bun-apps/$subj" "$work/ctl-$subj-ms.prog" 2> "$work/ctl-$subj-ms.build"; then
                           got=$(jsi_pbun_run "$work/ctl-$subj-ms.prog" "$root/test/js/bun-apps/$subj" "$work/runs/$id")
                         else got=$(printf 'fail\tnot built'); fi ;;
      *) got=$(printf 'none\tunknown mode %s' "$mode") ;;
    esac
    held=no; [ "${got%%$'\t'*}" = "$want" ] && held=yes
    [ $held = yes ] || bad=$((bad + 1))
    printf '%s\t%s\t%s %s%s judged %s, must %s\n' "$id" "$held" "$subj" "$mode" "${arg:+ $arg}" "$(printf '%s' "$got" | tr '\t' ' ')" "$want" >> "$work/controls.tsv"
  done 3< <(grep -v '^#' "$root/test/js/controls-programs.txt" | awk 'NF >= 3')
  rm -f "$work"/*.prog
  # the record: a row a sample, [NAME RESULT REASON]
  { echo ";; jsi's single executable's samples (doc/js/SPEC.md §14.1's JS9.5 row; JSS61 (b), queue 663): one row a sample of"
    echo ";; test/js/programs/, [NAME RESULT REASON], the program built by \`bin/jsi program\` (js2g's shapes, TamaGo's go) and run,"
    echo ";; judged by its stated output (want.out), its status and the AOT rule (no function of a unit known at build entered on"
    echo ";; the machine); JS11.3: and a row a Bun program of test/js/bun-apps/ (\`bin/jsi program --bun\`), judged by its check's"
    echo ";; two starts on one database. Written by \`bin/jsi program --check --record\`. Read with the Clojure reader."
    echo "["
    LC_ALL=C sort "$work/rows.tsv" | awk -F'\t' '{ r = $3; gsub(/\\/, "\\\\", r); gsub(/"/, "\\\"", r); printf "[\"%s\" :%s \"%s\"]\n", $1, $2, r }'
    echo "]"
  } > "$work/results.edn"
  rows=$(wc -l < "$work/rows.tsv")
  awk -F'\t' '$2 != "pass" { print "jsi program: FAIL " $1 ": " $3 }' "$work/rows.tsv"
  awk -F'\t' '{ print "jsi program: " ($2 == "yes" ? "held" : "BROKEN") " " $1 ": " $3 }' "$work/controls.tsv"
  local npass rc=0 rec=$root/test/js/programs-results.edn
  npass=$(awk -F'\t' '$2 == "pass"' "$work/rows.tsv" | wc -l)
  [ "$npass" = "$rows" ] && [ $bad = 0 ] && [ -s "$work/controls.tsv" ] || rc=1
  if [ $record = 1 ]; then
    if [ $rc = 0 ]; then cp "$work/results.edn" "$rec"; echo "jsi program: recorded $rec"
    else echo "jsi program: not recorded (the run does not hold)" >&2; fi
  elif ! cmp -s "$work/results.edn" "$rec"; then
    echo "jsi program: the results differ from $rec:" >&2; diff "$rec" "$work/results.edn" >&2 || true; rc=1
  fi
  echo "jsi program: $rows samples, $npass pass; $(wc -l < "$work/controls.tsv") controls, $bad not as they must be; wall $(( $(date -u +%s) - t0 )) s"
  [ $rc = 0 ] || { echo "jsi program: FAIL (the work: $work)" >&2; return 1; }
  echo "jsi program: ok"
}

jsi_program_main() {
  local dir= out= bun=0
  case ${1:-} in
    --check) jsi_program_check "$@"; return ;;
    ""|-h|--help) jsi_program_usage ;;
  esac
  while [ $# -gt 0 ]; do
    case $1 in
      --out) out=$2; shift ;;
      --bun) bun=1 ;;
      -*) jsi_program_usage ;;
      *) dir=$1 ;;
    esac
    shift
  done
  [ -n "$dir" ] && [ -d "$dir" ] || jsi_program_usage
  [ -z "$out" ] || { . "$root/bin/lib/out-path.bash" && arbace_out_ok "jsi program" "$out"; } || return 2
  jsi_aot_module || return 1
  [ -n "$out" ] || out=$jsi_program_dir/$(basename "$(cd "$dir" && pwd)")/$(basename "$(cd "$dir" && pwd)")
  case $out in /*) ;; *) out=$PWD/$out ;; esac
  mkdir -p "$(dirname "$out")"
  local tmp=$out.building
  if [ $bun = 1 ]; then jsi_pbun_build "$dir" "$tmp" || return 1; else jsi_program_build "$dir" "$tmp" || return 1; fi
  mv "$tmp" "$out"
  echo "$out"
}

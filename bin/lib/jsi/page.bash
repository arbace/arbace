# bin/jsi page (doc/js/SPEC.md §16.2-§16.3; JS7.1, queue 663): a page build's app run headless on jsi's page world
# (go/arbace/js/page: the browser's objects as rt's protocol objects, the WebGPU objects recording fakes, the virtual clock),
# and its check. Sourced by bin/jsi with its root and the verb's arguments; corpora.bash, build.bash and tools.bash sourced
# first.
#
#   page APP|PAGE [--frames N] [--input FILE] [--record FILE] [--search S] [--entry PATH] [--drop KIND.MEMBER]...
#                 [--dir GUEST=HOST]... [--dpr N] [--storage FILE] [--swap-channels] [--found-missing]   (JS7.2)
#                                   APP an app of test/js/web/ (a directory with page.edn), built by bin/js page into
#                                   .tmp/jsi/page/build/NAME first, or PAGE a page build's directory: its app/main.js run by
#                                   `jsi page` (the console on stdout, errors on stderr; --record the recording by frame)
#   page --check [--record | --essential] [--work DIR]
#                                   each app of test/js/web/ with expected/want.out built and run (frames.edn's :frames and
#                                   :input when it states frames, expected/args's options), judged by arbace.js.page by its
#                                   own statements, with the negative controls of test/js/controls-page.txt, every row not
#                                   passing in a class of test/js/divergences-page.edn, against test/js/page-results.edn;
#                                   JS7.5: the census of WebGPU's IDL members the apps reached held to
#                                   test/js/page-idl-census.edn (--record: these, and each app's expected/digests.edn,
#                                   written, from a run that holds)
#                                   --essential (JS7.8): test/js/essential-page.txt's rows alone with the controls whose
#                                   subject is one of them, each held to its record's row: its page/APP lines here (no census),
#                                   its js/NAME lines by bin/jsi shim --check --essential (bin/lib/jsi/shim.bash)
#   page --samples [--record] [--work DIR] [--only NAME,...]
#                                   JS7.7: the samples of webgpu-samples test/js/web/samples.edn lists in, run and their
#                                   streams recorded (bin/lib/jsi/samples.bash)
#
# The work (default .tmp/jsi/page/check): build/APP (the pages), runs/ID (status, out, err, frames.edn, census.tsv), plan.tsv,
# results.edn, census.edn.
# Memory: bin/js page under 1 GB a build; jsi page tens of MB, under ulimit -v 4 GiB; the judge one stage-0 process.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_page_usage() { sed -n '6,25p' "$root/bin/lib/jsi/page.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# jsi_page_build APP-DIR OUT: the app's page (bin/js page), quietly
jsi_page_build() {
  "$root/bin/js" page "$1" "$2" > "$2.log" 2>&1 || { echo "jsi page: bin/js page $1 failed: $(tail -1 "$2.log")" >&2; return 1; }
}

# jsi_page_run RUNDIR PAGE ARGS...: one run of jsi page: RUNDIR/{status,out,err,frames.edn}
jsi_page_run() {
  local o=$1 pg=$2 st=0; shift 2
  rm -rf "$o"; mkdir -p "$o"
  (ulimit -v 4194304; exec "$(jsi_exe)" page --record "$o/frames.edn" --census "$o/census.tsv" "$@" "$pg") > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
}

# jsi_page_args APP: the run's options from expected/frames.edn (--frames, --input) and expected/args, one a line
jsi_page_args() {
  local e=$root/test/js/web/$1/expected f n i
  f=$e/frames.edn
  if [ -f "$f" ]; then
    n=$(sed -n 's/^{:frames \([0-9]*\).*/\1/p' "$f")
    i=$(sed -n 's/^ *:input "\([^"]*\)".*/\1/p' "$f")
    [ -n "$n" ] && printf -- '--frames\n%s\n' "$n"
    [ -n "$i" ] && printf -- '--input\n%s\n' "$e/$i"
  fi
  # expected/args (JS7.2): more of jsi page's options, one a line, $EXPECTED the expected directory
  [ -f "$e/args" ] && sed "s|\$EXPECTED|$e|g" "$e/args"
  return 0
}

jsi_page_check() {
  local record=check work=$root/.tmp/jsi/page/check app apps=() id subj mode arg args extra essential=
  local controls=$root/test/js/controls-page.txt list=$root/test/js/essential-page.txt
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --essential) essential=1 ;;
      --work) work=$2; shift ;;
      *) jsi_page_usage ;;
    esac
    shift
  done
  if [ -n "$essential" ]; then
    [ "$record" = check ] || { echo "jsi page: --essential does not record" >&2; return 2; }
    [ "$work" != "$root/.tmp/jsi/page/check" ] || work=$root/.tmp/jsi/page/essential
  fi
  jsi_build
  jsi_work_clear "$work" || return 2; mkdir -p "$work/build" "$work/runs"
  if [ -n "$essential" ]; then
    # JS7.8: test/js/essential-page.txt's page/APP lines, and the controls of test/js/controls-page.txt whose subject is one
    # of them (its js/NAME lines are the shim's, run after)
    mapfile -t apps < <(awk '$1 ~ /^page\// { sub(/^page\//, "", $1); print $1 }' "$list")
    [ ${#apps[@]} -gt 0 ] || { echo "jsi page: $list names no page/ row" >&2; return 1; }
    for app in "${apps[@]}"; do
      [ -f "$root/test/js/web/$app/expected/want.out" ] || { echo "jsi page: $list: no app $app" >&2; return 1; }
    done
    awk -v apps=" ${apps[*]} " '/^#/ || NF == 0 { next } index(apps, " " $2 " ")' "$controls" > "$work/controls.txt"
    controls=$work/controls.txt
  else
    for app in "$root"/test/js/web/*/; do
      app=$(basename "$app")
      [ -f "$root/test/js/web/$app/expected/want.out" ] && apps+=("$app")
    done
  fi
  : > "$work/plan.tsv"
  for app in "${apps[@]}"; do
    jsi_page_build "$root/test/js/web/$app" "$work/build/$app" || return 1
    mapfile -t args < <(jsi_page_args "$app")
    jsi_page_run "$work/runs/$app" "$work/build/$app" ${args[@]+"${args[@]}"}
    printf 'page/%s\t%s\truns/%s\tself\t\n' "$app" "$app" "$app" >> "$work/plan.tsv"
  done
  # the negative controls: shift, vs, digit and self judge the subject's own run; input, args, storage and drop run it again
  while read -r id subj mode arg; do
    case $id in ''|'#'*) continue ;; esac
    case $mode in
      input)
        mapfile -t args < <(jsi_page_args "$subj" | sed "s|^$root/test/js/web/$subj/expected/[^/]*$|$root/test/js/web/$subj/expected/$arg|")
        jsi_page_run "$work/runs/ctl-${id##*/}" "$work/build/$subj" ${args[@]+"${args[@]}"}
        printf '%s\t%s\truns/ctl-%s\t%s\t%s\n' "$id" "$subj" "${id##*/}" "$mode" "$arg" >> "$work/plan.tsv" ;;
      args)
        mapfile -t args < <(jsi_page_args "$subj")
        read -r -a extra <<< "$arg"
        jsi_page_run "$work/runs/ctl-${id##*/}" "$work/build/$subj" ${args[@]+"${args[@]}"} "${extra[@]}"
        printf '%s\t%s\truns/ctl-%s\t%s\t%s\n' "$id" "$subj" "${id##*/}" "$mode" "$arg" >> "$work/plan.tsv" ;;
      storage)
        mapfile -t args < <(jsi_page_args "$subj")
        mkdir -p "$work/storage"; cp "$root/test/js/web/$subj/expected/$arg" "$work/storage/${id##*/}.tsv"
        jsi_page_run "$work/runs/ctl-${id##*/}" "$work/build/$subj" ${args[@]+"${args[@]}"} --storage "$work/storage/${id##*/}.tsv"
        printf '%s\t%s\truns/ctl-%s\t%s\t%s\n' "$id" "$subj" "${id##*/}" "$mode" "$arg" >> "$work/plan.tsv" ;;
      drop)
        mapfile -t args < <(jsi_page_args "$subj")
        jsi_page_run "$work/runs/ctl-${id##*/}" "$work/build/$subj" ${args[@]+"${args[@]}"} --drop "$arg"
        printf '%s\t%s\truns/ctl-%s\t%s\t%s\n' "$id" "$subj" "${id##*/}" "$mode" "$arg" >> "$work/plan.tsv" ;;
      *) printf '%s\t%s\truns/%s\t%s\t%s\n' "$id" "$subj" "$subj" "$mode" "$arg" >> "$work/plan.tsv" ;;
    esac
  done < "$controls"
  controls_listed "jsi page" "$controls" || return 1
  cd "$root"
  if [ -n "$essential" ]; then
    arbace_tool -m arbace.js.page check "$work" test/js/page-results.edn test/js/divergences-page.edn "$controls" essential || return 1
    # the essential list's shim rows (js/NAME) with their controls (bin/lib/jsi/shim.bash)
    . "$root/bin/lib/jsi/shim.bash"
    shim_check --essential "$list"
    return
  fi
  arbace_tool -m arbace.js.page check "$work" test/js/page-results.edn test/js/divergences-page.edn test/js/controls-page.txt "$record" || return 1
  jsi_page_census "$work" "$record" "$root/test/js/page-idl-census.edn" "the apps of test/js/web" --check "${apps[@]}"
}

# jsi_page_census WORK MODE REC WHAT VERB APP...: the census of WebGPU's IDL members the runs of APP... reached (JS7.5,
# doc/js/SPEC.md §16.3; JS7.7: its header names them, WHAT, and the option of bin/jsi page that writes it, VERB):
# each run's census.tsv (jsi page --census) summed into WORK/census.edn beside the IDL's own counts (jsi idl check), held to
# REC, or written there (MODE record)
jsi_page_census() {
  local work=$1 mode=$2 rec=$3 what=$4 verb=$5 app; shift 5
  (ulimit -v 4194304; "$(jsi_exe)" idl check) > "$work/idl.log" 2>&1 || { echo "jsi page: jsi idl check failed: $(grep -m1 FAILED "$work/idl.log")" >&2; return 1; }
  for app in "$@"; do [ ! -f "$work/runs/$app/census.tsv" ] || cat "$work/runs/$app/census.tsv"; done | awk -F'\t' -v logf="$work/idl.log" -v apps="$*" -v what="$what" -v verb="$verb" '
    { n[$1 "\t" $2] += $3; if (!($1 "\t" $2 in seen)) { seen[$1 "\t" $2] = 1; k[$1]++ } }
    END {
      print ";; The census of the WebGPU IDL the page world apps reach (doc/js/SPEC.md §16.3; JS7.5, queue 663): the IDL counts"
      print ";; (jsi idl check: webgpu.idl and the world IDL merged), then each member the runs of " what " (" apps ")"
      print ";; reached, with how many times: op (an operation called, by the interface that has it), attr (an attribute read),"
      print ";; member (a dictionary member given, by the dictionary that declares it), enum (an enum value given). Written by"
      print ";; `bin/jsi page " verb " --record`, held to by `bin/jsi page " verb "`. Read with the Clojure reader."
      printf "{:idl {"; sep = ""
      while ((getline l < logf) > 0) if (l ~ /^  [a-z]/ && l !~ /undefined:/) { sub(/^  /, "", l); v = l; sub(/.* /, "", v); sub(/ +[0-9]+$/, "", l); printf "%s\"%s\" %s", sep, l, v; sep = " " }
      printf "}\n :reached {:op %d :attr %d :member %d :enum %d}\n :members [\n", k["op"], k["attr"], k["member"], k["enum"]
      for (x in n) { split(x, p, "\t"); gsub(/"/, "\\\"", p[2]); rows[++m] = sprintf("  [\"%s\" \"%s\" %d]", p[1], p[2], n[x]) }
      for (i = 1; i <= m; i++) print rows[i] | "LC_ALL=C sort"
      close("LC_ALL=C sort")
      print " ]}"
    }' > "$work/census.edn"
  if [ "$mode" = record ]; then
    cp "$work/census.edn" "$rec"; echo "jsi page: $rec written"
  elif ! cmp -s "$work/census.edn" "$rec"; then
    echo "jsi page: FAILED: the IDL census differs from $rec ($work/census.edn; --record writes it)" >&2; return 1
  else
    echo "jsi page: the IDL census as recorded ($(grep -c '^  \[' "$rec") members reached)"
  fi
}

jsi_page_main() {
  local target pg
  case ${1:-} in
    --check) shift; jsi_page_check "$@"; return ;;
    --samples) shift; . "$root/bin/lib/jsi/samples.bash"; jsi_samples_check "$@"; return ;;
    ''|-*) jsi_page_usage ;;
  esac
  target=$1; shift
  jsi_build
  if [ -f "$target/page.edn" ]; then
    pg=$root/.tmp/jsi/page/build/$(basename "$(cd "$target" && pwd)")
    mkdir -p "$(dirname "$pg")"
    jsi_page_build "$target" "$pg" || return 1
  else
    pg=$target
  fi
  (ulimit -v 4194304; exec "$(jsi_exe)" page "$@" "$pg")
}

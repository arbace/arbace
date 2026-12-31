# bin/jsi page --samples (doc/js/SPEC.md §16.2-§16.3; JS7.7, queue 663): the subset of webgpu-samples
# test/js/web/samples.edn lists in, each run headless on jsi's page world and its stream recorded. Sourced by bin/jsi's page verb
# after bin/lib/jsi/page.bash.
#
#   page --samples [--record] [--work DIR] [--only NAME,...]
#                                   test/js/web/samples.edn held to the pinned tree (arbace.js.samples check, with its
#                                   control: a sample out by an asset flipped in must be refused); each sample in staged from
#                                   the tree (its files, page.edn naming its npm packages, body.txt from its index.html),
#                                   built by bin/js page (the pinned npm packages from the store, its .wgsl imports as
#                                   modules) and run by jsi page for the list's :frames with its body; the rows
#                                   [sample/NAME RESULT REASON] judged by arbace.js.page's samples verb (:recorded: the
#                                   stream, console and frames by their SHA-256, the one test/js/web/samples/NAME/digests.edn
#                                   records; :fail: it does not run, with its first missing piece, in a class of
#                                   test/js/divergences-page.edn), with test/js/controls-samples.txt's negative controls,
#                                   against test/js/page-results.edn's sample/ rows (the other rows kept); the IDL census of the
#                                   samples' runs held to test/js/page-idl-census-samples.edn. --record writes the rows, the
#                                   digests and the census from a run whose controls hold. --only runs those samples alone
#                                   (no record compared, nothing written).
#
# The work (default .tmp/jsi/page/samples): apps/NAME (staged), build/NAME (the pages), runs/ID (build, status, out, err,
# frames.edn, census.tsv), plan.tsv, results.edn, census.edn. Needs the corpora webgpu-samples and the four npm packages
# verified in the store (bin/repr-js corpus check webgpu-samples npm-dat.gui npm-wgpu-matrix npm-teapot npm-stats.js).
# Memory: bin/js page under 1 GB a build; jsi page under ulimit -v 4 GiB; the judge one stage-0 process.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_samples_check() {
  local record=check work=$root/.tmp/jsi/page/samples only="" tree nm frames id subj mode arg st names=() fr=()
  local list=test/js/web/samples.edn controls=$root/test/js/controls-samples.txt
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --work) work=$2; shift ;;
      --only) only=,$2,; shift ;;
      *) jsi_page_usage ;;
    esac
    shift
  done
  [ -n "$only" ] && [ "$record" = record ] && { echo "jsi page: --samples --only records nothing" >&2; return 2; }
  tree=$(jscorp_root webgpu-samples) || return 1
  jsi_build
  jsi_work_clear "$work" || return 2; mkdir -p "$work/apps" "$work/build" "$work/runs" "$work/lists"
  cd "$root"
  arbace_tool -m arbace.js.samples check "$tree" "$list" || { echo "jsi page: FAILED: $list is not held to the tree" >&2; return 1; }
  while IFS=$'\t' read -r nm frames; do
    [ -z "$only" ] || [[ $only == *",$nm,"* ]] || continue
    names+=("$nm"); fr+=("$frames")
  done < <(arbace_tool -m arbace.js.samples in "$list")
  if [ -n "$only" ]; then
    . "$root/bin/lib/core/named.bash" || return 1
    named_unjudged "jsi page --samples" <(tr ',' '\n' <<< "$only" | grep .) <(printf '%s\n' ${names[@]+"${names[@]}"}) || return 1
  fi
  : > "$work/plan.tsv"
  local i
  for i in "${!names[@]}"; do
    nm=${names[$i]}; frames=${fr[$i]}
    jsi_samples_one "$work" "$tree" "$nm" "runs/$nm" "$frames"
    printf 'sample/%s\t%s\truns/%s\tself\t%s\t\n' "$nm" "$nm" "$nm" "$frames" >> "$work/plan.tsv"
  done
  # the negative controls: vs judges the subject's own run by another's stream; drop and nobody run it again; list checks
  # the list with the subject flipped in
  if [ -z "$only" ]; then
    while read -r id subj mode arg; do
      case $id in ''|'#'*) continue ;; esac
      frames=$(arbace_tool -m arbace.js.samples in "$list" | awk -F'\t' -v n="$subj" '$1 == n { print $2 }')
      case $mode in
        vs) printf '%s\t%s\truns/%s\tvs\t%s\t%s\n' "$id" "$subj" "$subj" "$frames" "$arg" >> "$work/plan.tsv" ;;
        classed) printf '%s\t%s\truns/%s\tclassed\t%s\t\n' "$id" "$subj" "$subj" "$frames" >> "$work/plan.tsv" ;;
        drop|nobody)
          jsi_samples_one "$work" "$tree" "$subj" "runs/ctl-${id##*/}" "$frames" "$mode" "$arg"
          printf '%s\t%s\truns/ctl-%s\t%s\t%s\t%s\n' "$id" "$subj" "${id##*/}" "$mode" "$frames" "$arg" >> "$work/plan.tsv" ;;
        list)
          mkdir -p "$work/runs/ctl-${id##*/}"
          arbace_tool -m arbace.js.samples flip "$list" "$subj" "$work/lists/${id##*/}.edn"
          st=0; arbace_tool -m arbace.js.samples check "$tree" "$work/lists/${id##*/}.edn" > "$work/runs/ctl-${id##*/}/out" 2>&1 || st=$?
          grep -m1 'FAIL' "$work/runs/ctl-${id##*/}/out" > "$work/runs/ctl-${id##*/}/first" || true
          [ -s "$work/runs/ctl-${id##*/}/first" ] && cp "$work/runs/ctl-${id##*/}/first" "$work/runs/ctl-${id##*/}/out"
          echo "$st" > "$work/runs/ctl-${id##*/}/status"
          printf '%s\t%s\truns/ctl-%s\tlist\t0\t\n' "$id" "$subj" "${id##*/}" >> "$work/plan.tsv" ;;
        *) echo "jsi page: $controls: unknown mode $mode" >&2; return 1 ;;
      esac
    done < "$controls"
    controls_listed "jsi page --samples" "$controls" || return 1
    arbace_tool -m arbace.js.page samples "$work" test/js/page-results.edn test/js/divergences-page.edn \
      test/js/controls-samples.txt "$record" || return 1
    jsi_page_census "$work" "$record" "$root/test/js/page-idl-census-samples.edn" "the samples of test/js/web/samples.edn" --samples "${names[@]}"
  else
    : > "$work/controls.txt"
    arbace_tool -m arbace.js.page samples "$work" "$work/none.edn" test/js/divergences-page.edn "$work/controls.txt" only
  fi
}

# jsi_samples_one WORK TREE NAME RUN FRAMES [MODE ARG]: sample NAME staged, built and run into WORK/RUN; a build that stops
# writes RUN/build (its first line); MODE drop runs it without the table's member ARG, nobody without its body
jsi_samples_one() {
  local work=$1 tree=$2 nm=$3 run=$4 frames=$5 mode=${6:-} arg=${7:-} body extra=()
  local app=$work/apps/$nm pg=$work/build/$nm
  if [ ! -d "$pg" ] && [ ! -f "$work/build/$nm.failed" ]; then
    arbace_tool -m arbace.js.samples stage "$tree" test/js/web/samples.edn "$nm" "$app" > /dev/null \
      || { echo "jsi page: staging $nm failed" >&2; return 1; }
    "$root/bin/js" page "$app" "$pg" > "$pg.log" 2>&1 \
      || { grep -m1 'bin/js page' "$pg.log" | sed "s|$app/||g; s|$root/||g" > "$work/build/$nm.failed"; rm -rf "$pg"; }
  fi
  if [ -f "$work/build/$nm.failed" ]; then
    rm -rf "$work/$run"; mkdir -p "$work/$run"; cp "$work/build/$nm.failed" "$work/$run/build"; return 0
  fi
  body=$app/body.txt
  case $mode in
    drop) extra=(--drop "$arg") ;;
    nobody) : > "$work/apps/$nm.nobody.txt"; body=$work/apps/$nm.nobody.txt ;;
  esac
  jsi_page_run "$work/$run" "$pg" --frames "$frames" --body "$body" --entry "app/sample/$nm/main.js" ${extra[@]+"${extra[@]}"}
}

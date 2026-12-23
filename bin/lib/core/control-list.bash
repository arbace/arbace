# bin/lib/core/control-list.bash: a core verb's hand-written list of its negative controls judged against the controls its
# source defines, both ways (core-lists-1223, doc/core/SPEC.md §37.6). A10b found fourteen controls of jvm-eval defined and
# never run while the step passed (crs23-a10b-1223's cd4289e492): a control defined and not listed, listed and not defined,
# or listed and run to no result now fails by its name, and each verb's planted control (the list with its first control
# left out, and with a made-up one added) must fail by those names. Sourced by bin/lib/core/java-klass, java-emit,
# bound-sample, managed-sample and jvm-eval (whose judge compared its list until A10b landed; root-guarded: set $root to the
# checkout's absolute path before sourcing it by hand).
#
# Each verb reads "the controls its source defines" as its judge does, here by a fixed pattern where the controls are only
# arms of the source (a ctl? call, a switch's case, a comparison of the control's variable), with that pattern's own test
# (ctl_unread): every line of the source that mentions the control and that no pattern reads fails by file and line.
# test/gate/control-lists-test.bash plants the mutants of each verb's source and list, and of this helper's checks.
#
#   ctl_strings ERE FILE...              the first group of every match of ERE in the files, a word a line, sorted, unique
#   ctl_unread WHO MENTION READ SKIP FILE...
#                                        the reader's own test: each line with more matches of MENTION (an ERE; a comment line
#                                        aside) than of READ, once SKIP's matches (bindings, a switch's head) are taken out of
#                                        it, "FAIL WHO's reader: FILE:LINE ..."; status 1 when any
#   ctl_compare WHO SOURCE LISTED DEFINED
#                                        LISTED and DEFINED (words; DEFINED's PREFIX* a family, held by any listed PREFIX...
#                                        and holding them) both ways: "FAIL control NAME: defined in SOURCE but not in WHO's
#                                        list" or "... in WHO's list but not defined in SOURCE"; else one ok line; status 1
#                                        on a failure
#   ctl_results WHO LISTED RESULTS       each word of LISTED among RESULTS's, else "FAIL control NAME: in WHO's list and run
#                                        to no result"
#   ctl_planted WHO SOURCE LISTED DEFINED
#                                        the planted control WHO-list: ctl_compare with LISTED's first defined control left
#                                        out must fail by its name, and with ctl-planted-nowhere added must fail by that name
#   ctl_check WHO SOURCE LISTED DEFINED  ctl_compare, then ctl_planted
#   ctl_go_cases ERE FILE...             the quoted labels of the case lines of every Go switch whose line matches ERE, to the
#                                        brace that closes it at the switch's indentation (gofmt's); "" aside
#   ctl_words LIST GLOB / ctl_words_not LIST GLOB
#                                        LIST's words that match the shell pattern GLOB (that do not), in LIST's order
# Every line is "ok   " or "FAIL " after $CTL_INDENT (the verb's own indentation, default none).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1

ctl_strings() {
  local re=$1; shift
  grep -ohE -- "$re" "$@" 2> /dev/null | sed -E "s/^$re\$/\\1/" | sort -u
}

ctl_unread() {
  local who=$1 mention=$2 read=$3 skip=$4 f st=0 n text; shift 4
  for f in "$@"; do
    [ -f "$f" ] || { echo "${CTL_INDENT:-}FAIL $who's reader: no file ${f#$root/}"; st=1; continue; }
    while IFS= read -r text; do
      n=${text%%:*} text=${text#*:}
      [[ $text =~ ^[[:space:]]*(\;|//|#) ]] && continue
      # a comment after the code (Go's " // ", Clojure's " ;; ")
      text=$(sed -E 's#[[:space:]](//|;;)[[:space:]].*$##' <<< "$text")
      # what SKIP matches is no mention: a binding, a switch's head (taken out of the line, the rest still counted)
      if [ -n "$skip" ]; then while [[ $text =~ $skip ]] && [ -n "${BASH_REMATCH[0]}" ]; do text=${text/"${BASH_REMATCH[0]}"/}; done; fi
      # as many reads as mentions on the line: one read beside an unread mention is no cover
      [ "$(grep -oE -- "$read" <<< "$text" | wc -l)" -ge "$(grep -oE -- "$mention" <<< "$text" | wc -l)" ] && continue
      echo "${CTL_INDENT:-}FAIL $who's reader: ${f#$root/}:$n mentions a control and no pattern reads it: $(sed 's/^ *//' <<< "$text" | cut -c1-120)"
      st=1
    done < <(grep -nE -- "$mention" "$f")
  done
  return $st
}

ctl_go_cases() {
  local re=$1; shift
  CTL_RE=$re awk '
    BEGIN { re = ENVIRON["CTL_RE"] }
    !sw && $0 ~ re { sw = 1; match($0, /^[\t ]*/); ind = substr($0, 1, RLENGTH); next }
    sw && $0 == ind "}" { sw = 0; next }
    sw && index($0, ind "case ") == 1 { l = $0; while (match(l, /"[^"]*"/)) { print substr(l, RSTART + 1, RLENGTH - 2); l = substr(l, RSTART + RLENGTH) } }
  ' "$@" | grep -v '^$' | sort -u
}

# NAME DEFINED: 0 when NAME is one of DEFINED, or a member of one of its families
ctl_defined_has() {
  local n=$1 d
  for d in $2; do
    case $d in *'*') [[ $n == "${d%\*}"?* ]] && return 0 ;; *) [ "$n" = "$d" ] && return 0 ;; esac
  done
  return 1
}

ctl_compare() {
  local who=$1 src=$2 listed=$3 defined=$4 st=0 d l hit nl=0 nf=0
  for d in $defined; do
    case $d in
      *'*') nf=$((nf + 1)); hit=; for l in $listed; do [[ $l == "${d%\*}"?* ]] && { hit=1; break; }; done ;;
      *) hit=; for l in $listed; do [ "$l" = "$d" ] && { hit=1; break; }; done ;;
    esac
    [ -n "$hit" ] || { echo "${CTL_INDENT:-}FAIL control $d: defined in $src but not in $who's list"; st=1; }
  done
  for l in $listed; do
    nl=$((nl + 1))
    ctl_defined_has "$l" "$defined" || { echo "${CTL_INDENT:-}FAIL control $l: in $who's list but not defined in $src"; st=1; }
  done
  [ -n "$defined" ] || { echo "${CTL_INDENT:-}FAIL $who's control list: $src defines none (its reader found nothing)"; st=1; }
  [ $st = 0 ] && echo "${CTL_INDENT:-}ok   $who's control list: $nl controls, $src's $(wc -w <<< "$defined")$([ $nf = 0 ] || echo " ($nf of them families)"), both ways"
  return $st
}

ctl_results() {
  local who=$1 listed=$2 results=" $3 " l st=0
  for l in $listed; do
    [[ $results == *" $l "* ]] || { echo "${CTL_INDENT:-}FAIL control $l: in $who's list and run to no result"; st=1; }
  done
  [ $st = 0 ] && echo "${CTL_INDENT:-}ok   $who's controls: each of the $(wc -w <<< "$listed") listed run to its result"
  return $st
}

ctl_planted() {
  local who=$1 src=$2 listed=$3 defined=$4 first= l out st=0 nowhere=ctl-planted-nowhere
  for l in $listed; do [[ " $defined " == *" $l "* ]] && { first=$l; break; }; done
  if [ -z "$first" ]; then echo "${CTL_INDENT:-}FAIL control $who-list: no listed control is defined by name"; return 1; fi
  out=$(CTL_INDENT= ctl_compare "$who" "$src" "$(tr ' ' '\n' <<< "$listed" | grep -vxF -- "$first" | tr '\n' ' ')" "$defined")
  if [ $? = 0 ]; then echo "${CTL_INDENT:-}FAIL control $who-list: the list without $first passed"; st=1
  elif ! grep -qxF "FAIL control $first: defined in $src but not in $who's list" <<< "$out"; then
    echo "${CTL_INDENT:-}FAIL control $who-list: the list without $first failed, not by its name: $(head -1 <<< "$out")"; st=1; fi
  out=$(CTL_INDENT= ctl_compare "$who" "$src" "$listed $nowhere" "$defined")
  if [ $? = 0 ]; then echo "${CTL_INDENT:-}FAIL control $who-list: the list with $nowhere passed"; st=1
  elif ! grep -qxF "FAIL control $nowhere: in $who's list but not defined in $src" <<< "$out"; then
    echo "${CTL_INDENT:-}FAIL control $who-list: the list with $nowhere failed, not by its name: $(head -1 <<< "$out")"; st=1; fi
  [ $st = 0 ] && echo "${CTL_INDENT:-}ok   control $who-list: fails by name ($first left out of the list; $nowhere added)"
  return $st
}

ctl_check() {
  local st=0
  ctl_compare "$@" || st=1
  ctl_planted "$@" || st=1
  return $st
}

ctl_words() { local w; for w in $1; do [[ $w == $2 ]] && printf '%s ' "$w"; done; return 0; }
ctl_words_not() { local w; for w in $1; do [[ $w == $2 ]] || printf '%s ' "$w"; done; return 0; }

# The programs' IR route of bin/cppi check and check --aot (doc/cpp/CPP-SURVEY.md, "As built: cpp-90"; CP240), sourced after
# bin/lib/tools.bash, with ir1 (the oracle's IR of one program) defined and exported and work set:
#   cppi_ir_route TODO JOBS   each program of TODO (ID STD ARGS PATH) its IR in $work/files/ID/x.ll and ir.status, by
#                             CPPI_ROUTE: clang (the default: clang++ -O0 -S -emit-llvm, ir1), ours (Arbace's front end and code
#                             generator, arbace.cpp.codegen gen-batch, no clang: a program it refuses is ir.status 98, its class in
#                             ir.log), auto (ours for a program whose options are all ones our route models, clang++ for the rest
#                             and for those ours refuses, but one refused for a pinned header that is nowhere here fails as by ours). $work/files/ID/route says which made the IR.
# The options our route models (CP350 (a), decided 2026-11-10): the preprocessor's -D, -U and -I, and -fexceptions and -fno-exceptions
# (the target's predefined macros follow them, cpp/target/dialect.edn's option deltas; the code generator's landing pads are
# behaviour-neutral where g++ accepts the program); -std= is the list's STD, and -O*, -w and -pedantic never reach ARGS (cppi_opts:
# the -O0 shape is kept, a program's behaviour is its verdict). Every program by ours is given its ARGS. Queue 439 (DECISION 439-1):
# -fstrict-enums too: clang's -O0 IR is the same with and without it (its !range metadata on enum loads is written from -O1 only,
# CodeGenFunction::EmitLoadOfScalar), no macro follows it, and our route ignores it (gxx-dg-run's torture/pr50189.C).
# ftrapv-1224 (the user's decision of 16:05 UTC, relayed by main): -ftrapv too, which cppi_opts keeps only where it wins over -fwrapv
# and -fno-strict-overflow (gcc's last one wins): the code generator checks the program's signed + - * and unary - as g++'s code does,
# abort where it overflows (arbace.cpp.codegen/trapv!). Given to clang (a program ours refuses), it ends as clang's -ftrapv code ends.
cppi_route_modelled() { # cppi_route_modelled ARGS: 0 when every option of ARGS is one our route models
  local o
  for o in $1; do
    case $o in -D*|-U*|-I*|-fexceptions|-fno-exceptions|-fstrict-enums|-ftrapv) ;; *) return 1 ;; esac
  done
  return 0
}
# c-options-cpp-1223 (main's rulings 4-6 and the four drops, built as recommended, not ruled by the user): the options the run route refuses by
# name, whatever CPPI_ROUTE: neither our route nor clang's is given the program, its row `option-refused OPTION: WHY`
# (arbace.cpp.check's ir-row; test/cpp/divergences.edn's permissive and option-refused). ARGS reach here through cppi_opts
# (bin/lib/cppi/lists.bash), which gives an -fabi-version=, an -fabi-compat-version=, an -O level, -f(no-)range-for-ext-temps and
# -fstrong-eval-order's spellings only when they are refused (not the default).
# The allow-list's C++ column says the same of our own route (arbace.repr.c.host/option-rules, its :std-default rows at the
# program's standard; the reader's CP3), each spelling matched whole on both sides.
cppi_run_refusal() { # cppi_run_refusal ARGS PATH: the first refused option's `OPTION: WHY`, nothing when none
  local o p=$2
  : "${cppi_instr:?cppi_run_refusal: bin/lib/cppi/lists.bash first (cppi_instr)}"
  for o in $1; do
    case $o in
      -fpermissive) echo "$o: g++ makes some errors warnings, and our front end does not know which (the run route judges no warning)"; return ;;
      -fabi-version=*) echo "$o: a C++ ABI other than g++ 15.2's default 20 (c-family/c-opts.cc), which the run route does not lay out"; return ;;
      -fabi-compat-version=*) echo "$o: ABI compatibility aliases other than g++ 15.2's default 13 (c-family/c-opts.cc), which the run route does not make"; return ;;
      -fnew-ttp-matching|-fno-new-ttp-matching) echo "$o: which template template arguments match (P0522R0) chosen by hand, a change of meaning the run route does not model"; return ;;
      -fno-implicit-templates) echo "$o: no implicit instantiation of the templates a program uses, which may then not link"; return ;;
      -Ofast|-ffast-math) echo "$o: gcc's arithmetic rewritten past IEEE's, and its macros (C's table, :fp)"; return ;;
      -include|-imacros) echo "$o: a file read before the program's first line, which the run route does not read"; return ;;
      -fconcepts) echo "$o: concepts before C++20, and __cpp_concepts, which the run route does not turn on"; return ;;
      -fexcess-precision=*) echo "$o: _Float16's excess precision other than the standard's default (c-family/c-opts.cc)"; return ;;
      -O|-O[0-9]*|-Os|-Og|-Oz) echo "$o: the program names __OPTIMIZE__ or __NO_INLINE__, whose value its -O level sets, and the run judges at -O0"; return ;;
      -funsigned-bitfields|-fno-signed-bitfields) echo "$o: plain bit-fields unsigned, a layout other than x86-64's psABI (C's table refuses it, :layout)"; return ;;
      -frange-for-ext-temps|-fno-range-for-ext-temps) echo "$o: the range-based for's temporaries' lifetime other than the standard's default (on from C++23: c-family/c-opts.cc)"; return ;;
      -fstrong-eval-order|-fno-strong-eval-order|-fstrong-eval-order=*) echo "$o: an evaluation order other than the standard's default (all from C++17, some before: c-family/c-opts.cc)"; return ;;
      -ffreestanding) echo "$o: a freestanding program (g++ 15.2's __STDC_HOSTED__ 0, kept 0 by a later -fhosted, and no builtin), which the run route does not apply"; return ;;
      -fno-builtin) echo "$o: gcc's builtins off (a program's own printf or abs called where g++ expands or folds the builtin), which the run route does not model"; return ;;
      -ftrapv) ;; # ftrapv-1224: our code generator checks the program's signed arithmetic as g++'s code (arbace.cpp.codegen/trapv!)
      -fsanitize*|-fno-sanitize*) echo "$o: instrumentation the program does not call (C's table, :instr): a run with no report is not the test the option asks for"; return ;;
      *) if [[ $o =~ $cppi_instr ]]; then
           echo "$o: instrumentation the program does not call, files it does not write (C's table, :instr): a run with no profile is not the test the option asks for"; return
         fi
         if [[ $o =~ $cppi_mean ]]; then echo "$o: a change of meaning the run route does not reproduce (C's table refuses it for C++, arbace.repr.c.host/option-rules)"; return; fi ;;&
      -fno-threadsafe-statics)
        if cppi_code_names "$p" '<thread>|<future>|pthread|std::(j?thread|async)'; then
          echo "$o: local statics initialised without a guard in a program that starts threads"; return
        fi ;;
    esac
  done
}
# The default route (CP240 (b), decided 2026-11-07): clang until the night's comparison (bin/cppi route-compare over the samples, the
# runtime and gxx-dg-run's sampling, eval and AOT) holds every pass; then this one word becomes auto, the records are written again
# (--record) and bin/lib/cppi/check's header names it (doc/cpp/CPP-SURVEY.md, "As built: cpp-target")
cppi_route_default=auto
cppi_ir_route() {
  local todo=$1 jobs=$2 route=${CPPI_ROUTE:-$cppi_route_default} rest
  case $route in clang|ours|auto) ;; *) echo "cppi: CPPI_ROUTE is clang, ours or auto" >&2; return 2 ;; esac
  # c-options-cpp-1223: a program with an option the run route refuses by name (cppi_run_refusal) is given to neither route:
  # ir.status 98, route `refused`, ir.log its words
  local todo0=$todo i s a p why
  todo=$todo0.kept; : > "$todo"
  tr '\t' '\037' < "$todo0" > "$todo0.r"
  while IFS=$'\037' read -r i s a p; do
    why=$(cppi_run_refusal "$a" "$p")
    if [ -n "$why" ]; then
      rm -rf "$work/files/$i"; mkdir -p "$work/files/$i"
      echo 98 > "$work/files/$i/ir.status"; echo refused > "$work/files/$i/route"; printf '%s\n' "$why" > "$work/files/$i/ir.log"
    else
      printf '%s\t%s\t%s\t%s\n' "$i" "$s" "$a" "$p" >> "$todo"
    fi
  done < "$todo0.r"
  rest=$todo
  if [ "$route" != clang ]; then
    rest=$todo.clang; : > "$rest"
    tr '\t' '\037' < "$todo" | while IFS=$'\037' read -r i s a p; do
      if [ "$route" = auto ] && ! cppi_route_modelled "$a"; then continue; fi
      printf '%s\t%s\t%s\t%s\n' "$p" "$s" "$work/files/$i" "$a"
    done > "$todo.ours"
    awk -F'\t' '{ print $3 }' "$todo.ours" | while IFS= read -r d; do rm -rf "$d"; mkdir -p "$d"; done
    if [ -s "$todo.ours" ]; then
      # libstdc++'s headers from the tree made without g++ (CP241 (b); REPR_CPP_HEADERS=host: the host's installed tree)
      . "$root/bin/lib/repr-cpp/sysroot.bash"; cpp_sysroot || return 1
      # gate-split (2026-11-20, doc/GATE-DIET-SURVEY.md, "The long single steps split"): CPPI_GEN_JOBS (default 1, one process for
      # the list as before) generators at once, one process a program (gen-batch makes each program's IR alone, gen-one: the same
      # IR either way), each at GOMEMLIMIT (about 1.6 GB); their lines put together in the list's order
      local gj=${CPPI_GEN_JOBS:-1}
      if [ "$gj" -le 1 ] || [ "$(wc -l < "$todo.ours")" -le 1 ]; then
        GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} arbace_tool -m arbace.cpp.codegen gen-batch "$todo.ours" > "$todo.ours.log" 2>&1 || { tail -5 "$todo.ours.log" >&2; return 1; }
      else
        rm -rf "$todo.ours.d"; mkdir -p "$todo.ours.d"
        awk -v d="$todo.ours.d" '{ f = sprintf("%s/%05d", d, NR); print > f; close(f) }' "$todo.ours"
        # (background jobs of this shell, at most gj at once: arbace_tool is a function of it, not exported)
        local f gst=0 running=0
        for f in "$todo.ours.d"/[0-9]*[0-9]; do
          ( GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} arbace_tool -m arbace.cpp.codegen gen-batch "$f" > "$f.log" 2>&1; echo $? > "$f.st" ) &
          running=$((running + 1))
          if [ "$running" -ge "$gj" ]; then wait -n; running=$((running - 1)); fi
        done
        wait
        : > "$todo.ours.log"
        for f in "$todo.ours.d"/[0-9]*[0-9]; do
          cat "$f.log" >> "$todo.ours.log"
          [ "$(cat "$f.st" 2>"$TMPDIR/cppi-gen.err")" = 0 ] || { gst=1; tail -5 "$f.log" >&2; }
        done
        rm -rf "$todo.ours.d"
        [ $gst = 0 ] || return 1
      fi
    fi
    # the fields read with a separator that is no whitespace (cpp-target): IFS=tab collapsed an empty options field, so a program ours
    # refused that has no options fell back to clang with its path as its options (its pack's key then STALE)
    tr '\t' '\037' < "$todo" > "$todo.us"
    while IFS=$'\037' read -r i s a p; do
      local d=$work/files/$i
      if [ -f "$d/gen.ll" ] && [ ! -f "$d/gen.refused" ]; then
        cp "$d/gen.ll" "$d/x.ll"; echo 0 > "$d/ir.status"; echo ours > "$d/route"; echo 0 > "$d/ir.secs"
      elif [ "$route" = ours ] || cpp_lib c_lib_refused "$d/gen.refused"; then # (sysroot-libraries-1223: a pinned header that is nowhere is no gap of ours clang may fill)
        mkdir -p "$d"; echo 98 > "$d/ir.status"; echo ours > "$d/route"
        { printf 'our route refused: '; cat "$d/gen.refused" 2>"$TMPDIR/cppi-route.err" || echo "not generated"; } > "$d/ir.log"
      else
        # CP263 (a): our refusal kept apart (ir1 makes the directory afresh) and put back beside clang's IR or rejection
        if [ -f "$d/gen.refused" ]; then mkdir -p "$(dirname "$work/ours-refused/$i")"; cp "$d/gen.refused" "$work/ours-refused/$i"; fi
        printf '%s\t%s\t%s\t%s\n' "$i" "$s" "$a" "$p" >> "$rest"
      fi
    done < "$todo.us"
  fi
  # shellcheck disable=SC2016
  tr '\t\n' '\037\0' < "$rest" | xargs -0 -r -P "$jobs" -I{} nice bash -c 'IFS=$'"'"'\037'"'"' read -r i s a p <<< "$1"; ir1 "$i" "$s" "$a" "$p"; echo clang > "$work/files/$i/route"' _ {}
  # CP263 (a): a program our route refused, its IR then clang's or clang's rejection: arbace.cpp.check's ir-row reads gen.refused
  if [ -d "$work/ours-refused" ]; then
    (cd "$work/ours-refused" && find . -type f) | sed 's|^\./||' | while IFS= read -r i; do
      [ -d "$work/files/$i" ] && cp "$work/ours-refused/$i" "$work/files/$i/gen.refused"
    done
    rm -rf "$work/ours-refused"
  fi
  echo "cppi: the IR of $(wc -l < "$todo0") programs by route: $(find "$work/files" -name route -newer "$todo0" -exec cat {} + | sort | uniq -c | awk '{printf "%s%s %s", (n++ ? ", " : ""), $2, $1}') (CPPI_ROUTE=$route)" >&2
}

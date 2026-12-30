# pipe-search: pipes whose reader may leave before the writer has done

In `WRITER | grep -q X`, grep leaves at the first match. If the writer still writes, it dies by SIGPIPE, and under `set -o pipefail` the pipe's status is 141 although X is there. It happens now and then, the oftener the more the writer writes. `! WRITER | grep -q BAD || fail` then passes although BAD is there.

```
python3 -I pipe-search.py PATH...            # scripts or folders; only the places to look at
python3 -I pipe-search.py --all PATH...      # every pipe with such a reader, with its reason
python3 -I pipe-search.py --tsv PATH...      # as a table
python3 -I pipe-search.py --self-test control.txt
```

Python 3's standard library is all it needs. It runs nothing and writes nothing. The places go to standard output, the counts to standard error. Status: 0 everything read, 1 a script could not be read or a control failed, 2 wrong use. Places found do not change the status: it is a search, not a check. About 800 scripts take 15 seconds.

In a folder it takes the files with a shell's name (`.sh`, `.bash`, ...) or first line, and what those read in with `.` or `source`. Name others as arguments. Give a script and its libraries in one call, or the folder that holds them all: functions and options are followed through `.` and `source`.

## What it says of a place

`FILE:LINE [what a killed writer does] READER options` (`e` errexit, `p` pipefail, `?` a library that no script given here reads in), the pipe, and where its status goes. The most dangerous come first:

| what a killed writer does | the form |
|---|---|
| takes the branch | `if ! W \| grep -q X; then` |
| is seen as 0 | `! W \| grep -q X`, then `$?` |
| skips what follows \|\| | `! W \| grep -q X \|\| fail` |
| runs what follows && | `! W \| grep -q X && ok` |
| skips the branch | `if W \| grep -q X; then` |
| skips &&, runs \|\| | `W \| grep -q X && bad \|\| ok` |
| the others | as they say |

Whether green or red comes out wrongly depends on what stands in the branch. That is for a reader to see.

These cannot go wrong, or not by this fault, and show only with `--all`: `no pipefail`; `status lost` (`$( )` in a word, inside `$( )` or `<( )`, `local x=$(..)`, in the background); `statement without errexit`; `|| true`; `the reader's own failure` (cmp, diff, sort -c, a loop that leaves by a failure: the pipe has that status); `asleep` (the function is named by no script's own shell, only in a child of `bash -c`, which has no pipefail); `one line`.

**`one line`:** `tail -n 1`, `head -n 1`, `sed -n 1p`, a fixed text and the like. So `|| ! tail -n 1 F | grep -qv X` is harmless as far as this fault goes. The reason is not that the line comes in one piece: a tail that was watched wrote 5,000 bytes in several pieces. But grep decides at the line's end, and that is in the last piece. Tried 2,000 times each with lines of 60, 5,000 and 200,000 bytes: never wrong. With 2,500 lines in place of one: 19 wrong. **What stays:** if F is missing or empty, `! tail -n 1 F | grep -qv X` is true. The counts name the one-line writers behind a `!` for that reason.

## What it does not see

- whether the writer writes enough. Two writes are enough for `grep -q`; `head` behind a writer of less than the pipe's 64 KB was never seen to fail. A program that collects its output writes a short one in one piece. bash's `printf '%s\n' "$@"` writes once for each word;
- readers other than grep, head, sed, awk, read, mapfile, dd, od, xxd, hexdump, functions, blocks and loops: a Python or Perl program that stops reading, for example;
- a command or function whose name is in a variable; `.` and `source` with a name in a variable (counted); `eval`'s text; scripts sent through ssh or a container; Makefiles, workflow files;
- `set +e` and `set +o pipefail` after they were set, and errexit's rest inside `if` and `||`: it holds them for in force, so it says too much there, not too little;
- pipefail that a script gets from outside (`bash -o pipefail SCRIPT`, SHELLOPTS).

## The controls

`control.txt` is a shell script by its content (not by its name, so that nothing takes its pipes for real ones). It holds the forms, each with the answer the search must give, those that are harmless too. The rest of the self-test asks how options and functions pass from file to file. 80 checks. 29 changed copies of the search, each with one rule taken out or bent, all fail it.

test/bin/quiet-grep-check.bash is the check that keeps the form out: it knows less (every pipe into a quiet grep, whether it can go wrong or not) and says yes or no.

# The great-great milestone: a fresh repository — survey and plan

Status: survey and plan, 2026-12-09, at the user's request (the user's plan of 2026-12-09, below). This is a design document
only. No code under `arbace/`, `go/`, `bin/`, `tools/` or `test/` changed, and nothing on GitHub. The only file written is this
one. Nothing here is adopted: the decisions are the user's, as proposals GGS1-GGS24 (§9). The milestones are GG1-GG6 (§8).

Base: branch `ggm-survey-1209` from `mac/next` `695b18534` (main `bb3b4b54e` plus next's work and the journal entry "the seeds
move out of git to release assets"). The work was reading and light counting, no build, no gate, no lock, no fetch from GitHub:

- CLAUDE.md (816 lines, 99 KB on next), doc/AGENDA.md, doc/JOURNAL.md, doc/CORE-SURVEY.md, doc/IOS-REPL-SURVEY.md, and the three
  surveys this one follows in form: doc/GATE-DIET-SURVEY.md, doc/JDK-OPTIONAL-SURVEY.md, doc/STANDALONE-SURVEY.md;
- `bin/seed`, `bin/lib/seed-go.bash`, `bin/lib/host.bash`, `bin/lib/tools.bash` (`frozen_clojure`), `bin/lib/frozen.bash`
  (`frozen_jar`), `bin/lib/version.bash`, `bin/lib/jdk26u.bash`, `bin/gate` (`--pins`, `clean_launch`, `rotation_check`),
  `bin/lib/gate-run.bash` (`plan_inputs`), `test/gate/plan.ae` (the rotation's `counted`), `bin/oracle-records`, `bin/arbace-go`
  (`gate_key`), `test/gate/steps.edn` (279 steps), `test/gate/crops/*.edn` (18 fragments), `test/gate/loads.edn` (235 entries),
  `test/gate/caches.edn`, `test/asm/corpora.edn`, `test/docs/claude-md-test.bash`;
- every line of `bin/`, `test/`, `tools/` and `arbace/` that runs `git show`, `archive`, `log`, `describe`, `rev-list`,
  `cat-file`, `clone`, `worktree add`, `fetch` or looks up a tag (§3.1 lists them all);
- `git ls-tree -l`, `git rev-list`, `git for-each-ref` and `git merge-base` on the local repository and the remote `mac`; one
  pack of the next head's commit alone (`git rev-list --objects --max-count=1 | git pack-objects`, 6 s) for the fresh repository's
  size; `.tmp/keep/deleted-branches-1209.txt` (the 12-09 cleanup's list); the store's rotation records
  (`.tmp/gate-pass/_rotation/*.runs`, read only);
- the trees of `/root/kernel-demo` and `/root/ghidra-demo` (bare repositories), by `git grep` only.

Sizes are git's blob sizes (`git ls-tree -l`) unless a row says otherwise. Counts of citations are `grep -F` counts; a count from a
heuristic is marked **estimate**.

## Summary

- **The cut is two commits, verifiable with git alone** (§1). The fresh repository's root is an orphan commit made by
  `git commit-tree` from the tree of arbace-2026's final tag: the same tree object, so `ROOT^{tree}` equals `TAG^{tree}` byte for
  byte, checkable by anyone with one shallow fetch of the tag. The trim is the second commit, every removal in its diff. A shallow
  clone cannot be pushed as the new history (its root keeps its parent), so `commit-tree` is the way.
- **The fresh repository is about a tenth of the old one.** The local pack is 1,017 MiB (12,899 commits on next; 478 MB of it the
  34 seed versions). A pack of the next head's commit alone is 148 MB, 47 MB of it the seed; without the seed about 101 MB
  (**estimate**: 148 less the seed's 46.8 MB, which xz leaves incompressible). The trim takes about 3 MB more (§4).
- **The seeds as release assets** (§2): one release per seed, tag `seed-<first 8 of its SHA-256>`, asset `arbace-seed-go.tar.xz`;
  git keeps the pin and a list of where to fetch it (`seed/arbace-seed-go.tar.xz.url`); `bin/seed` fetches only when it builds or
  verifies, into the main checkout's `.tmp/seeds/SHA256.tar.xz`, from that cache, then the Mac's bare repository (an orphan branch
  `seeds`, as `oracle-packs` already is), then GitHub. The change moves `gate_key` (`bin/seed`, `bin/lib/seed-go.bash`, and
  `bin/lib/version.bash` for the describe filter, GGS7): it rides a key window.
- **The history the tools read from git** (§3): 17 readers.
  - Six need arbace-2026's history in a fresh clone: the frozen `clojure/` (tag `arbace-for-java-26-v1`; seven full-tier steps
    and `bin/gate --pins`, which fails without the tag), the frozen jar (tag `-v4`, oracle tier), `bin/seed --verify` (the current
    seed was printed at `a53c2f83`, an arbace-2026 commit), `bin/gate-unit-keys seed-units REV`, and two old versions of
    `bin/heavy-lock` that `test/gate/heavy-lock-test.bash` reads by SHA (its cases 6 and 14, skipped without them).
  - One needs the old commits only as a list: the rotation's record counts passes made at ancestors of HEAD (`git rev-list`), so
    after the cut no earlier pass counts, and `bin/gate --full --clean` refuses an incomplete rotation.
  - The rest need nothing old: the version's describe (`git describe --tags`), `--ref` and `--newest` of `bin/crops-score`, the
    night's fetch, the gate's own commit and status.
  - Proposed: a resolver `bin/lib/arbace2026.bash` and a tool `bin/arbace-2026 fetch|check`, modelled on `bin/lib/jdk26u.bash`: a
    pinned commit and tree id per ref, fetched shallow from github.com/arbace/arbace-2026 into the main checkout's
    `.tmp/arbace-2026.git`; the two old `heavy-lock` versions vendored as test fixtures; the rotation's arbace-2026 commits (15 of
    them in the store today) committed as a list the planner adds to the ancestors.
- **The trim, measured** (§4). The gate's declarations reach all but 342 of the 25,365 tracked files: 317 of the 342 are docs,
  and only the parked parts reach the box.
  - **Leaves at the cut**, about 2.2 MB in roughly 490 files and no record of the core: `box/` (158 files, 0.9 MB), the eight
    `bin/box-*` scripts (123 KB), `tamago/goos/` (297, 0.9 MB), the box's records and tests (8 files, 62 KB), `tools/chrootrun`
    and `tools/elfsyms`, the Makefile's 13 box targets, three box-only surveys and the iOS survey. Three more box-only pieces sit
    in files `gate_key` hashes: the `GOOS=tamago` files of `go/arbace/jrt` and `overlay/go`, the `--box` paths of `bin/arbace-go`
    and `bin/goi`, and `arbace/box/{build,elf,print,rebuild}.ae` (920 lines, embedded); they leave too, and the rebuild they
    cost is one the cut needs anyway.
  - **Kept**: the box's seven arm64 assembly files that arm64's REAP row reads (corpus `:a64-box`, seven `:pass` rows of
    `test/asm/roundtrip-results-arm64.edn`) move to `test/asm/` as corpus data, so the row is unchanged.
  - **Entangled, resolution deferred** (the user): `tamago/goroot/` (31.7 MB: goi's table, repr/go's native reader, `gate_key`, the
    javac key, the gc copy), `tamago/cmd/` (30.3 MB: the generated gc syntax and compile closure in `go/arbace/repr/go/internal/`,
    28 MB, `arbace.go.gc`, RISC-V's rvgo), the store and spawn (`arbace.box`, `arbace.box.host` under `RT.load`, jrt's
    `store`/`spawn`, `HostStore`/`HostSpawn`), `arbace.box.plan` (repr/go's loader), `arbace.box.convert` with
    `bin/tamago-vendor` and `bin/toolchain-vendor`, `bin/lib/box-overlay.bash`, `tools/goplan`, and doc/go/BOX-NOTES.md (cited by
    `RT`, `Compiler`, `main`, `tls`, `http`).
  - **The UI experiments are docs only**: no code, no branch (the 12-09 cleanup's 241 deleted branches include none); the
    macOS UI and the iOS app are doc/IOS-REPL-SURVEY.md and four mentions.
- **The documents** (§5). On next, `doc/` holds 319 files (28 MB): 145 Markdown documents of Arbace's own (46 surveys, 19 specs,
  16 notes, 4 reviews, 60 others), alliin's record (168 files, 8 MB) and 6 others.
  - Code cites 117 of the 145 at least four times; 14 are cited by no code, 4 of them live (the agenda, the core survey, the JS
    survey, the pending j2g decision).
  - Nine docs are data the code reads: four crops' `SPEC.md`, STG-SPEC, `java-surface.edn`, `java-base-coverage.edn`, `BUILD.md`,
    and GATE-SURVEY for the `claude-md` step.
  - Recommended: a doc stays when code, a record, CLAUDE.md or the agenda's open work cites it; the rest stay only in arbace-2026,
    listed in one index.
  - CLAUDE.md becomes a contract of about 120-150 lines; its detail goes to a reference document. `test/docs/claude-md-test.bash`
    is rewritten with it.
- **The freeze** (§6). To land or port first: window-1210 (+31 commits, a key window), jv5-1209 (+2), rf14a-compiled-front (+11),
  d628-2-1209 (+1), mlir2-rsqrt (+15), `mac/mlir2-P-print` (+2) and `mac/mlir2-Q-translate` (+5), and seven older side branches.
  Only `queue` and `oracle-packs` (orphan histories, both on the Mac's bare repository) move unchanged. The frozen branches, the
  17 tags and the `archive/*` tags stay in arbace-2026.
- **The proof** (§7): `bin/gate --full --clean` in a clone of the new GitHub repository, with no alternates and no arbace-2026
  refs, because a `--shared` clone of this host's repository would still find the old objects and tags and hide a missed reader.
  It runs with the seed fetched from its asset, stage 0 built, the history fetched by pin, and `bin/reap` and
  `bin/crops-score --judge --strict` equal to the final tag's records.
- **Plan: GG1-GG6, about 7.5-12.5 working days and 3-4 nights** (about 6-10 elapsed with GG1 and GG2 in parallel), probably 1.5-2.5 calendar weeks with agents. Two `gate_key` moves:
  GG1+GG2 in one key window before the cut, and the trim's key-moving part, whose rebuild the proof needs anyway.

## 0. The request, and what is decided

The user's plan (2026-12-09):

- rename the GitHub repository arbace/arbace to **arbace-2026**, which keeps the full history; then create a fresh **arbace**
  repository from a shallow copy of arbace-2026, with no history;
- in the fresh repository, trim the side parts: the box (the TamaGo guest and its monitor) and the UI experiments (the macOS UI and
  the iOS app, parked since 2026-10-26). They will become projects of their own later;
- the fresh repository is for the essentials of the Arbace common representation, with the crops as interfaces (doc/CORE-SURVEY.md:
  CRS1 (c), CRS2 (b) decided; doc/AGENDA.md item 6, "the refocus").

Decided: history is not rewritten (arbace-2026 keeps it); the seeds move out of git to GitHub release assets before the
great-great milestone, git keeping the pin, `bin/seed` fetching by pin (doc/JOURNAL.md, 2026-12-09). The user: no sections on the
rename's side effects (stars, redirects), and the entangled box is to be discussed later: inventoried here, its resolution
deferred, not planned.

Words: **arbace-2026** is the renamed repository and its history; **the final tag** is the tag on arbace-2026's last main commit
(GGS2); **the root** is the fresh repository's first commit; **the trim** its second; **a reader** is code that reads something of
git's history.

## 1. The cut, verifiable

### 1.1 How git makes it

A commit is its tree, its parents, its author, its committer and its message. The tree object is content-addressed, so a new commit
with the same tree object and no parent has the same tree hash and a different commit hash. `git commit-tree TREE -m MSG` makes
exactly that, without a checkout (so no attribute, filter or end-of-line conversion can touch a file). The fresh repository's
root is then provably the final tag's tree. Its history is one commit, which the trim follows.

A shallow clone (`git clone --depth 1`) is not the way. Its root commit still names its parent, which it lacks, and GitHub
refuses a push of such a commit to an empty repository ("shallow update not allowed"). `git checkout --orphan` with
`git commit` would also work, but it goes through the index and the working tree: `commit-tree` is the shorter and the exact one.

### 1.2 The commands

On this host, in arbace/arbace before the rename (the freeze point F on main, §6; GGS2 names the tag):

```
git tag -a arbace-2026-final -m "arbace-2026's last commit: the cut to the fresh repository (doc/GREAT-GREAT-SURVEY.md)" F
git push origin arbace-2026-final main
```

Then the user, on GitHub: rename arbace/arbace to arbace/arbace-2026; create an empty arbace/arbace (no README, no licence file,
nothing that makes a commit). Then here:

```
T=$(git rev-parse 'arbace-2026-final^{tree}')
C=$(git rev-parse 'arbace-2026-final^{commit}')
R=$(git commit-tree "$T" -m "Arbace: the tree of arbace-2026's arbace-2026-final (https://github.com/arbace/arbace-2026,
commit $C, tree $T), with no history (doc/GREAT-GREAT-SURVEY.md, GG4)")
test "$(git rev-parse "$R^{tree}")" = "$T"            # the same tree object
test -z "$(git log -1 --format=%P "$R")"              # no parent
git worktree add -b fresh-main .tmp/worktrees/cut "$R"
#   ... the trim (§4.2, §5): git rm, the edits the removals force, the documents; one commit
git -C .tmp/worktrees/cut commit
git push https://github.com/arbace/arbace.git fresh-main:refs/heads/main
```

Verification in a clone of the new repository, by anyone (a scratch directory; the tag is fetched only to compare):

```
git clone https://github.com/arbace/arbace.git v && cd v
root=$(git rev-list --max-parents=0 HEAD)              # one root
git cat-file -p "$root" | sed -n '1,2p'                 # "tree T", then "author": no "parent" line
git fetch --depth 1 https://github.com/arbace/arbace-2026.git tag arbace-2026-final
test "$(git rev-parse "$root^{tree}")" = "$(git rev-parse 'arbace-2026-final^{tree}')" && echo "root = arbace-2026-final, byte for byte"
git diff --stat "$root" "$root"-trim-commit-sha         # the trim, all of it (git show --stat HEAD when it is HEAD)
```

The fetch of the tag adds one commit object; its tree is the root's, already present, so the comparison costs nothing more.

### 1.3 What the record says

- The root's message names arbace-2026's URL, the tag, its commit and its tree (above).
- The trim's message lists the removed paths by top-level directory with their counts (`git diff --stat --diff-filter=D`), and the
  edits the removals force.
- The new journal's first entry (GGS18) names the same four facts and the rule for old SHAs: **a commit SHA cited in a kept
  document, record or comment names an arbace-2026 commit** (read at github.com/arbace/arbace-2026/commit/SHA, or `bin/arbace-2026
  show SHA:PATH`, GGS10). The kept tree cites old commits about 3,700 times in `doc/`, 300 times in `test/` records' `:commit`,
  `:from` and `:at` values, and 61 times in code comments (**estimate**: hexadecimal words of 9-40 characters with a letter and a
  digit).
- README (6), the journal (9), the agenda (6) and six other docs (9) name `github.com/arbace/arbace` 30 times, mostly `blob/TAG/...` links. Once the fresh repository takes the name,
  GitHub's redirect to arbace-2026 stops, so the trim rewrites those links to `arbace-2026` (a `sed` over 9 files; the journal's entries stay as written, it starts over).

## 2. The seeds as release assets

### 2.1 Today

`seed/arbace-seed-go.tar.xz` (46.8 MB, 7,136 files and 528 MB unpacked, printed at `a53c2f83`, describe
`arbace-reaps-4-crops-v1-7454-ga53c2f839eca`) is pinned by `seed/arbace-seed-go.tar.xz.sha256` (`c8aea390...`). The 34 versions in
next's history (2026-10-13 to 11-30) are 478 MB of the 1,017 MiB pack.

- **The archive is read by** `bin/seed` (`go_check`, which every verb runs first: `--check`, `--build`, `--kept`, `--link`,
  `--verify`), `bin/lib/seed-go.bash` (`--make`'s committed-path rule), `bin/lib/host.bash` (only the pin:
  `target/seed/seed.sha256` against it), `bin/gate-unit-keys seed-units REV` (`git show REV:seed/...`), `test/gate/audit.ae` (the
  `:stage0` host's allowed reads), and `test/gate/seed-make-test.bash` and `host-seed-test.bash` (fabricated trees).
- **The gate**: the pre step `seed` runs `bin/seed --check`, always, in about a second; `stage0` runs `bin/seed --build --no-aot`,
  which keeps stage 0 by its pins line. `gate_key` hashes the pin file, `bin/seed` and `bin/lib/` (`seed-go.bash`, `version.bash`),
  not the archive.

### 2.2 The design

- **Names.** One GitHub release per seed. Its tag is `seed-` and the first 8 hexadecimal digits of the archive's SHA-256 (the
  ids the agenda already uses, "the seeds `3c48859d`, `c8aea390`"). Its one asset is `arbace-seed-go.tar.xz`, so the URL is
  `https://github.com/arbace/arbace/releases/download/seed-c8aea390/arbace-seed-go.tar.xz`. The release's notes name the pin, the
  commit the seed was printed from (SEED.edn's `:version`) and the commit that pinned it. One release per seed (GGS3 (a)) keeps
  each seed's page immutable, so GitHub's immutable releases can lock it; one release holding all (GGS3 (b)) needs edits forever.
- **The pin and where to fetch.** `seed/arbace-seed-go.tar.xz.sha256` stays one `sha256sum` line: five readers `cut` its first
  field. Beside it goes `seed/arbace-seed-go.tar.xz.url`, the places to fetch from, tried in order (GGS4):

  ```
  # The seed's places (bin/seed --fetch), tried in order; the pin is the .sha256 beside this file.
  mirror mac seeds c8aea39087caf5690a0c22255e3ffa25da110e168e18bb1b33527bf7ce254de3.tar.xz
  https://github.com/arbace/arbace/releases/download/seed-c8aea390/arbace-seed-go.tar.xz
  https://github.com/arbace/arbace-2026/releases/download/seed-c8aea390/arbace-seed-go.tar.xz
  ```

  The URL is a hint, never the trust: the bytes must have the pinned SHA-256, else they are discarded.
- **The cache.** `.tmp/seeds/SHA256.tar.xz` in the main checkout (found as `bin/lib/jdk26u.bash` finds its store: the worktrees
  and the clean run's clones share it). Its row in `test/gate/caches.edn`:
  `{:path ".tmp/seeds" :where :main :owner "bin/seed --fetch" :rule :keep :doc "seeds fetched by pin (SHA256.tar.xz); the pinned
  one never pruned"}`. Whether older ones are kept is a later `[:count 3]`, once `seed-units` needs them (GGS8).
- **The fetch order** (GGS5): `ARBACE_SEED_GO` when set (a local file, as today, still checked against the pin); else the cache;
  else the Mac's bare repository, an orphan branch `seeds` of `NAME/SHA256.tar.xz` commits, which the main checkout's remote `mac`
  serves. That branch is the mechanism `bin/oracle-records mirror|fetch` already uses for `oracle-packs` (ORS3 (a); 47 packs,
  118 MB). Last comes GitHub by the URL lines, with `curl -fsSL` as `bin/repr-c` fetches gcc's tarball. `ARBACE_SEED_OFFLINE=1`
  skips the network: no cached seed then fails, naming the cache path and the URL.
- **What fetches.** Only `--build` when it must build (stage 0 not kept by its pins line), `--verify`, `--fetch` and
  `--check --fetch`. `--kept` and `--link` compare pins and need no archive; today they call `go_check`, which requires one, and
  that changes. So a host whose stage 0 is kept never downloads.
- **The gate** (GGS6). The `seed` step (`bin/seed --check`) checks the pin's form, the `.url` file's form and the cached archive
  when present, fetching nothing. `stage0` fetches on a miss through `--build`. `bin/gate --pins`, the clean run's first step,
  runs `bin/seed --check --fetch`: the externals are checked by their pins there (GT7). The audit's `:stage0` reads
  (`test/gate/audit.ae`) name `.tmp/seeds/` in place of the archive's path.
- **`--make`** writes the archive into the cache and the pin into `seed/`, and adds the URL lines for the new id. It prints the
  publishing commands but runs none, because they are a GitHub write: `gh release create seed-ID ARCHIVE --notes ...` and
  `bin/seed --mirror --push` (the `seeds` branch to `mac`). A new verb `bin/seed --published` checks the GitHub URL (`curl -fsI`)
  and the mirror. The night's fast-forward push and a push by hand run it first, so origin's main never pins a seed nobody can
  fetch (GGS9).
- **`--verify [REV]`** fetches the seed by pin and prints it again at REV. REV defaults to SEED.edn's commit, `a53c2f83` for the
  current seed: an arbace-2026 commit, so after the cut it comes from GGS10's history store and the fixpoint runs in a worktree of
  that store. A seed made after the cut is printed at a commit of the fresh repository, and its `--verify` needs nothing old.
- **The describe** (GGS7). A release's tag is a git tag in the repository. With `git describe --tags` (`bin/lib/version.bash`,
  `bin/lib/fresh.bash`), a `seed-*` tag on main's history would become every build's version (`seed-c8aea390-12-g...`). So the
  describe takes `--match 'arbace-*'`: only the milestone tags name versions, as today.
- **The Mac VM** reaches `/root/arbace-mac.git` over SSH and builds stage 0 on arm64. It fetches the seed from the `seeds` branch,
  with no need for GitHub access (not measured whether it has any).
- **The clean run's fresh clone** finds the main checkout's cache (`main_checkout`). The proof (§7) clones from GitHub and still
  finds it. A host with no cache fetches from the mirror or GitHub.

### 2.3 Before the cut, and at it

The move must land before the final tag, else the 47 MB archive is in the root. In arbace/arbace: the commit removing
`seed/arbace-seed-go.tar.xz` from the tree, with `.url` and the code, after the release `seed-c8aea390` is published (by the user,
or by the main session on the user's word) and mirrored. At the rename, the release moves with the repository to arbace-2026 (the
third URL line). At the cut, the same asset is published again under the same release tag in the fresh arbace/arbace (the second
URL line), so arbace-2026's checkouts and the fresh repository's resolve the seed by either line. Only the current seed is
published (GGS8 (a)); the 33 older ones stay in arbace-2026's history.

`bin/seed`, `bin/lib/seed-go.bash` and `bin/lib/version.bash` are `gate_key`'s, so the move is one gate build (13,179 s at
`be3d7933`, 2026-12-08). It goes in a key window with GG2 (§8).

**Correction (queue 654, report 653's F1, 2026-12-10): what the cut does to the history's places, unlike the seed's.** The seed's
second URL line (`github.com/arbace/arbace/releases/...`) stays: the asset is published again in the fresh repository, so the line
answers before and after the cut. The history's resolver is different (§3.2). Its fourth place, `https://github.com/arbace/arbace`,
names today's repository only until the rename. After the rename the fresh repository at that URL holds none of the pinned commits,
so GG4's trim commit drops that place. The pin of `arbace-2026-final` also goes in the trim commit, not at the freeze. A tree cannot
hold its own commit's id, and the root's tree must equal the tag's (§1.2), so no commit of arbace-2026 can carry that pin.

## 3. The history the tools read from git

### 3.1 The readers

Every line of `bin/`, `test/`, `tools/` and `arbace/` that reads git history, from the grep of §0's base; the box's own scripts are
left out (they leave, §4.2). "Fresh clone" is a clone of the new repository: two commits, no arbace-2026 tag or object.

| # | Reader | What it reads | Tier | In a fresh clone | Proposed |
|---|---|---|---|---|---|
| H1 | `bin/lib/tools.bash` `frozen_clojure` (callers: `bin/lib/repr-java/{check,parse-check,front-check,roundtrip}`, `bin/lib/repr-clojure/check`, `bin/javac-vendor` 1192, `bin/clojure-tests`, `bin/corpus-dedup`) | tag `arbace-for-java-26-v1`'s `clojure/` by `git archive` (1,044 files, 4.9 MB, 812 `.class` of 1.9 MB; xz 0.87 MB), checked against `test/frozen-clojure.sha256` | full (repr-java, repr-java-parse/front/roundtrip `baseline`, repr-clojure, javac-verify's classes) | **fails**: "the frozen clojure/ comes from the tag ..., which this repository lacks" | the tag's commit fetched by pin (GGS10 (a)) |
| H2 | `bin/gate` `--pins` (809) | `refs/tags/arbace-for-java-26-v1` | the clean run's first step | **fails**: "pins: FAILED: no tag arbace-for-java-26-v1" | the pin of H1 checked instead |
| H3 | `bin/lib/frozen.bash` `frozen_jar` | `git worktree add` of tag `arbace-for-java-26-v4`, built on the JVM, pinned by `test/oracle/frozen-jar.sha256` | oracle | fails where the jar is not cached (`.tmp/oracle-frozen/`) | the same fetch; the cached jar is pinned and enough |
| H4 | `bin/seed --verify` | `git worktree add` of SEED.edn's `:commit` (`a53c2f83`) | by hand (the night of a re-seed) | fails: "no worktree of a53c2f83" | the same fetch (§2.2) |
| H5 | `bin/gate-unit-keys seed-units REV` | `git show REV:seed/arbace-seed-go.tar.xz` and the pins | by hand | fails for any REV (no archive in git after GG1) | the seed by pin at REV (its `.sha256` from git, the bytes from the cache or a release) |
| H6 | `test/gate/heavy-lock-test.bash` (in `gate-tests`) | `git show 903b053e4:bin/heavy-lock`, `f9374cfdf:bin/heavy-lock` (the one-slot and two-slot versions, for cases 6 and 14) | full | cases 6 and 14 **skipped** ("not in this clone's history"): a silent loss | both files vendored as fixtures (`test/gate/fixtures/heavy-lock-903b053e4`, `-f9374cfdf`; GGS11) |
| H7 | `test/gate/pass-write-test.bash REV`, `test/java/audited-marker-test.bash` (`AUDITED_TEST_REV`) | `git show REV:...` of an earlier version, by hand | by hand | works for a REV of the fresh history; an old REV through GGS10 | unchanged |
| H8 | `bin/lib/repr-go/plan-check --base REV` | `git show REV:arbace/box/plan.ae` | by hand | as H7 | unchanged |
| H9 | `bin/lib/gate-run.bash` `plan_inputs`, `bin/gate` `rotation_check` (`test/gate/plan.ae` `counted`) | `git rev-list HEAD`: a rotated part's runs count only at an ancestor of HEAD (review 181) | nightly, weekly, the clean run | no arbace-2026 run counts; the rotation's record restarts and `bin/gate --full --clean` refuses ("the rotation's record is incomplete") until seven nights pass | a committed list of the store's arbace-2026 run commits (15 today), added to the ancestors (GGS12 (a)) |
| H10 | `bin/gate` `clean_launch` | `git clone --shared` of the local repository's common directory | the clean run | fine in itself; but on this host the clone sees every local tag and, by alternates, every old object, so H1-H6 would pass there and fail elsewhere | the proof clones from GitHub (GGS22) |
| H11 | `bin/lib/version.bash` `arbace_version`, `bin/lib/fresh.bash`, `bin/oi` 2311 | `git describe --tags --always --dirty` | every build | no tag reachable: the describe is the abbreviated commit, a valid version | `--match 'arbace-*'` (GGS7); the fresh repository's first tag after the proof |
| H12 | `bin/pyi` `runtime_c_from_source` | `git cat-file -e COMMIT` of an executable's version commit, then `git diff COMMIT` of crt and ci | pyi's runs | stage 0's commit (`a53c2f83`) is absent: crt and ci evaluated from source (slower, correct, the existing fallback) | unchanged; a re-seed after the cut removes the case |
| H13 | `test/crops/score.ae` `--ref REF`, `--newest` | `git ls-tree`/`show` of a ref; `for-each-ref refs/remotes/mac` against `test/crops/crops.edn`'s `:branches` | `crops-score` | refs only: works | unchanged (the branches' names restart on `mac`) |
| H14 | `bin/jrt-convert predict` | `git log -1 -- jdk/forms` (the commit that last wrote the committed conversion) | by hand | the root or a later commit: the same tree, so the same answer | unchanged |
| H15 | `bin/oracle-records fetch` | `git fetch mac oracle-packs` (an orphan branch: the packs by pin) | the steps that read packs, on a host without them | unchanged: the branch is not history of main | unchanged (GGS24) |
| H16 | `bin/night`, `bin/gate` headers, `bin/gate-demos`, `bin/lib/gate-run.bash` (`for-each-ref --merged`), `bin/lib/repr-cpp/ppref` (`git diff HEAD`), `bin/markers-check` | the upstream, HEAD, the branches | night, by hand | works | unchanged |
| H17 | doc/AGENDA.md's "`git show e1b520659:doc/AGENDA.md`", `9d841f72b`, the journals' links at the tags | old commits, by people | — | absent | the new agenda names arbace-2026 for them |

Not history, so out of the table: `bin/jdk26u` (jdk26u's own commit), `bin/hsi`, `bin/lib/repr-haskell/inputs.bash`,
`bin/clojure-tests` and `bin/lib/repr-clojure/check` (upstream Clojure, nofib and GHC's corpora fetched by commit), and
`bin/repr-c`, `bin/repr-ocaml` and `bin/repr-scheme` (go-whim's pinned trees). All of them fetch upstream trees by pin.

### 3.2 The history by pin (H1-H5)

As `bin/lib/jdk26u.bash` (JO1, JDO1 (b), JDO2 (a)) resolves jdk26u, a resolver `bin/lib/arbace2026.bash` and a tool `bin/arbace-2026`:

- **The pins**, in the resolver: `ARBACE2026_URL=https://github.com/arbace/arbace-2026` and, for each ref a tool reads, its commit
  and tree id: `arbace-for-java-26-v1` (H1, H2), `arbace-for-java-26-v4` (H3), the current seed's commit `a53c2f83` (H4) and
  `arbace-2026-final` (for the record and `show`). Git's object ids are the check, as JDO2 (a) made them for jdk26u.
  `arbace-2026-final`'s pin goes in GG4's trim commit in the fresh repository, never in a commit of arbace-2026 (correction,
  queue 654: §2.3; the trim's edit below).
- **The store**: the main checkout's `.tmp/arbace-2026.git`, a bare repository. `bin/arbace-2026 fetch REF` runs
  `git fetch --depth 1 URL COMMIT` (GitHub serves a reachable commit by id), then checks `COMMIT^{tree}`. `bin/arbace-2026 check`
  verifies every pinned ref present. `bin/arbace-2026 show SHA:PATH` reads an old file for a person (H7, H17). On this host, before
  the local old objects are dropped (GGS19), `ARBACE2026_REPO=/root/arbace` serves the fetch with no network.
- **Callers**: `frozen_clojure` takes `git -C STORE archive COMMIT clojure` where it took the local tag, and the `.rev` and digest
  checks stay; `frozen_jar` and `bin/seed --verify` use `git -C STORE worktree add`; `--pins` checks the store's tree ids.
- **The trim's edit to the resolver** (correction, queue 654, report 653's F1; written down here, made by GG4's trim commit and
  not before: the file is on the key window and in every clone of arbace-2026). The line numbers are `bin/lib/arbace2026.bash`'s
  at `window-1210` `733bde6e4`. `C` and `T` are the commit and tree of §1.2's `arbace-2026-final`.

  ```
  :36  ARBACE2026_PLACES="main mac $ARBACE2026_URL https://github.com/arbace/arbace"
    ->  ARBACE2026_PLACES="main mac $ARBACE2026_URL"
  :38  # the pins: NAME COMMIT TREE. arbace-2026-final joins them at the freeze (GG3, GGS2 (a)).
    ->  # the pins: NAME COMMIT TREE. arbace-2026-final joined them in the fresh repository's trim commit (GG4).
  the pins' here-document, after seed-c8aea390-printed's line:
    +   arbace-2026-final C T
  the header's ARBACE2026_PLACES paragraph: "then arbace/arbace (today's repository until the rename: ...)" removed, so the
  places read: main, mac, then GitHub's arbace-2026
  ```

  Then, at the trim commit: `bin/arbace-2026 fetch arbace-2026-final` and `bin/arbace-2026 check` (the new pin served and its tree
  id checked), and `test/gate/arbace2026-test.bash` (none of its cases names the fourth place at `window-1210`).
- **Out of `gate_key`**, as `jdk26u.bash` is (queue 111's list of libraries no build reads): a step that reads the history declares
  the resolver's pin line. Editing `bin/lib/tools.bash` and `bin/lib/frozen.bash` still moves `gate_key`, hence GG2 rides GG1's
  key window.

The alternative, vendoring the frozen `clojure/` as a pinned `test/frozen/clojure.tar.xz` (0.87 MB with its `.class` files), makes
H1 and H2 need no network. It does not help H3 or H4, and it puts back into git a tree main left on purpose (GGS10 (b)).

## 4. The trim list, measured

### 4.1 What the core needs

The gate's declarations were read as the planner reads them (approximately: every path-like string of `test/gate/steps.edn` and
its 18 fragments, the roots `gate_key`, `arbace_runtime_key` and the javac keys hash, and the scripts the Makefile runs; a script
`python3 -I` over `git ls-files`). They reach **all but 342 of the 25,365 tracked files**.

- **The 342**: 317 under `doc/` (alliin's record among them), 13 files of seven `tools/` helpers (each one read by its crop's
  script, except `tools/chrootrun`, which is the box's), and `README.md`, `Makefile`, `VERSION`, `.gitignore`, `.gitattributes`.
  Nothing of the core's code is orphaned.
- **The box is reached**, but only through what is parked:
  - `box/` through the clean-only parts `box` and `purego` of `repr-go-native`, the `:a64-box` corpus (`asm-arm64-essential`
    declares `"box/"`) and the Makefile's box targets;
  - `tamago/goos/` through the clean-only parts `goos-amd64` and `goos-arm64`;
  - the `bin/box-*` scripts through the Makefile alone.
- **The load closures** (`test/gate/loads.edn`) name every `arbace/box/*.ae` in 24 to 53 steps' closures (go-build, diffcheck, the
  Java levels, programs, suite-aot, repr-go, goi). That is because they are embedded in the executable (`arbace_embedded_sources`
  is `arbace/` less the crops'): it is not use. Only `arbace.box` (the store), `arbace.box.host` (`RT.load`) and
  `arbace.box.plan` (repr/go's loader) are required by core namespaces (`arbace/main.ae`, `arbace/tls.ae`, `RT.ae`,
  `arbace/repr/go/{load,parse}.ae`).

### 4.2 Leaves at the cut (the box that the core does not use, and the UI)

| Path | Files | Size | Cited by the core | Note |
|---|---:|---:|---|---|
| `box/go/` but the seven arm64 `.s` | 146 | 0.79 MB | `repr-go-native`'s clean-only part `box` (dropped with it) | the monitor, launcher, board, test guests, purego |
| `box/go/arbace/box/**/*_arm64.s` | 7 | 0.10 MB | **yes**: corpus `:a64-box` (`test/asm/corpora.edn`), 7 `:pass` rows of `test/asm/roundtrip-results-arm64.edn`, REAP's arm64 read and print cells | **moved**, not removed: `test/asm/corpora/a64-box/` with the same relative paths, so the ids (`a64-box/board-boot_arm64`, ...) and the row stay; LICENSE.md's purego entry (Apache 2.0) narrowed to the five files |
| `box/mac/`, `box/README.md` | 5 | 0.01 MB | no | the Mac's launcher bundle |
| `bin/box-{arm64-vm,convert,mac-bundle,rebuild,smoke,suite,tools,vendor}` | 8 | 0.12 MB | Makefile only | |
| `tamago/goos/` | 297 | 0.88 MB | `repr-go-native`'s clean-only parts `goos-amd64`, `goos-arm64` (dropped) | TamaGo's `goos` module, the guest's board |
| `test/arbace-box-results.edn`, `test/oracle/known-go-box-amd64.edn`, `test/goi/box.txt`, `test/goi/check-box{-amd64,-arm64,-known,-known-arm64}.edn`, `test/box-build/` | 8 | 0.06 MB | `bin/goi check --box` (leaves below), Makefile | |
| `tools/chrootrun`, `tools/elfsyms` | 4 | 0.01 MB | `arbace.box.rebuild`; `bin/arbace-go --box` | |
| the Makefile's targets `box`, `box-smoke`, `box-oracle`, `box-suite`, `box-goi`, `box-tools`, `box-rebuild`, `box-convert`, `mac-bundle`, `mac-bundle-convert`, `arm64-vm-check`, `arm64-vm-goi`, `box-vendor-verify` | 13 | — | `check-makefile` holds each to its script | `tamago-verify` and `toolchain-verify` stay with the entangled (§4.3) |
| doc/IOS-REPL-SURVEY.md, doc/go/KERNEL-USER-SURVEY.md, doc/go/HOST-VM-SURVEY.md, doc/go/BOX-SURVEY.md | 4 | 0.19 MB | 0, 0, 1, 2 code citations | the UI and the box's surveys (§5) |
| **in files `gate_key` hashes** (moves the key): `go/arbace/jrt/{hostbox,netbox,spawn,management}_tamago.ae`, `overlay/go/syscall/fs_tamago.ae`, `bin/arbace-go`'s `--box` paths (77 lines name the box), `bin/goi`'s `check --box` (97), `arbace/box/{build,elf,print,rebuild}.ae` (920 lines, embedded, required by no core namespace) | 9 + 2 edited | 0.07 MB + the edits | built only for `GOOS=tamago`, or embedded unused | GGS13 (a): in the trim, one rebuild (the proof builds fresh anyway) |
| **the UI** | 0 | — | — | no code, no branch: the macOS UI and the iOS app exist only as doc/IOS-REPL-SURVEY.md and four mentions (AGENDA, CLAUDE.md, ALPINE.md, MARMOT-SURVEY.md); none of the 241 branches the 12-09 cleanup deleted is one |

Total leaving: about 490 files and 2.2 MB of blobs, besides the documents of §5.1. The pack shrinks by about 1 MB (**estimate**: Go forms compress about 4:1).
`test/gate/steps.edn` loses `repr-go-native`'s clean-only parts `goos-amd64`, `goos-arm64`, `box` and `purego`, and
`asm-arm64-essential`'s `"box/"` input becomes the moved corpus (inside `:asm-arm64`'s crop paths, `test/asm/`). LICENSE.md loses
go-whim's box entry (lines 114-143, but the C23 delta's entries, which stay) and `tamago/goos/`'s.

### 4.3 The entangled box: inventory, resolution deferred

What the core uses of the box's trees, so the later discussion starts from a list. Nothing here is planned (the user).

| # | Part | Size | What of the core uses it |
|---|---|---:|---|
| E1 | `tamago/goroot/` (TamaGo's std as Go forms; 2,269 files) | 31.7 MB | goi's table (the `tamago-amd64`/`tamago-arm64` configurations, `bin/goi --config`), goi's checker's corpora, repr/go's native reader (`tamago/goroot/go/go/`: go/parser, scanner, ast, token interpreted by stage 0 until a re-seed carries GP7; `bin/repr-go` 478 `--forms`), `gate_key`, `arbace_javac_key`, `bin/generated-check` (the gc copy's `internal/` packages); steps `goi*`, `programs`, `generated`, `repr-go` |
| E2 | `tamago/cmd/` (Go's toolchain as Go forms; 766 files) | 30.3 MB | `bin/generated-check` regenerating `go/arbace/repr/go/internal/syntax` (gc's parser, `arbace.repr.go.syntax`, GP6) and `internal/gc` (cmd/compile's closure, `arbace.go.gc`: goi's errorcheck on gc's passes; 713 files, 28 MB); `arbace/go/escape.ae`; RISC-V's rvgo (`test/gate/crops/asm.edn` `:rvgo`, `bin/repr-asm` 431-471); `repr-go-native`'s part `cmd-linux-amd64` (daily) and `cmd-tamago-*` (clean-only); `test/crops/independence.edn`'s statement on TamaGo's go |
| E3 | the store and spawn: `arbace/box.ae` (`arbace.box`, 366 lines), `arbace/box/host.ae` (`RT.load`'s store entries, `ARBACE_PATH` `store:`), `go/arbace/jrt/{store,store_linux,spawn,spawn_linux}.ae`, `overlay/jdk/java.base/jdk/internal/jrt/{HostStore,HostSpawn}.java`, `go/arbace/crt/spawn*.ae` | — | `arbace/main.ae` (`ref:NAME` scripts), `arbace/tls.ae` (`ref:` roots), `RT.ae`, `bin/lib/store-checks.bash` (the smoke test), pyi's and cf2g's spawn |
| E4 | `arbace/box/plan.ae` (go list's part, 1,020 lines), `tools/goplan`, `bin/lib/repr-go/plan-check` | — | repr/go's loader (`arbace.repr.go.load`, `parse`), goi's and repr/asm's keys (`bin/goi` 275, 1400, 2007; `bin/repr-asm` 638) |
| E5 | `arbace/box/convert.ae` (488 lines), `bin/tamago-vendor`, `bin/toolchain-vendor` | — | the conversion and verification of E1 and E2 (parked out of `--full` since 2026-10-26, but the only provenance of those forms) |
| E6 | `bin/lib/box-overlay.bash` | 1.5 KB | `bin/arbace-go`, `bin/tamago-vendor`, `prepare-fail-test`'s inputs |
| E7 | doc/go/BOX-NOTES.md | 0.27 MB | the as-built record of S1-S8, the store and the native host layers: cited by `RT`, `Compiler`, `main`, `tls`, `tls/host`, `http`, `build/go`, `j2g/{jrt,main}` |
| E8 | the tags `arbace-box-amd64-v1`, `arbace-box-arm64-v1`, `arbace-inside-itself-v1` | — | none: they stay in arbace-2026 |

Two facts for the later discussion. E1 and E2 are the bulk of what the core reads (62 MB of forms), and they are TamaGo's tree
only by origin: goi and repr/go read them as Go's std and toolchain. Moving them to a neutral name (`goroot/`, `gocmd/`) would
untangle most of the box by renaming alone, but it moves `gate_key` and every pin that names the paths. E3 is the one part where
the box's design lives in the runtime.

### 4.4 Other parked or orphaned parts

- **Harnesses in no gate step** (CLAUDE.md: "older differential harnesses, in no gate step"): `bin/j2g-check` (35 lines),
  `bin/j2g-evalproof` (51) with `test/j2g/eval` (3 files, 23 KB), and `bin/net-check` (133; its `test/net/` is `go-smoke`'s
  input, so it stays). Also by hand only: `bin/j2g-rank`, `bin/java-speed`, `bin/rust-unicode`, `bin/gate-unit-keys`,
  `bin/gate-demos`, `bin/jrt-coverage`. GGS15 (a) keeps them: they cost nothing and the refocus will prune with the core's design.
- **History records**: `test/gate/clean-arbace-reaps-3-crops-v2.edn`, `clean-arbace-reaps-4-crops-v1.edn` (the clean records of
  two arbace-2026 milestones; no code reads them, CLAUDE.md cites them). They leave with arbace-2026, and the proof writes the new
  repository's first.
- **Not parked, so they stay**: alliin's harvest (`jvm/alliin/`, doc/jvm/alliin/ 168 files and 8 MB, `test/jvm/alliin/`), which is
  JV5's input (branch jv5-1209); doc/js/JS-SURVEY.md (a crop to come); the oracle tier's JVM pieces (`bin/lib/frozen.bash`,
  `bin/lib/java26.bash`).

### 4.5 Before and after

| | arbace-2026 (next, 12-09) | the fresh repository after the trim |
|---|---:|---:|
| commits | 12,899 (main 12,172) | 2 |
| local pack | 1,017 MiB | about 100 MB (**estimate**, §Summary) |
| tracked files | 25,365 | about 24,860 (the box, about 490; the documents that leave, about 14, alliin's record kept, §5.1) |
| blobs | 586.7 MB (46.8 the seed) | about 537 MB (less the seed, the box's 2.2 MB and the documents' 0.8 MB) |
| largest file | 46.8 MB (the seed) | 36.8 MB (`go/arbace/clib/ctypestest/aot/prog.ae`) |

## 5. The documents

### 5.1 What stays

Measured on next: `doc/` holds 319 files (28 MB): 145 Markdown documents of Arbace's own, alliin's record (168 files, 8.0 MB,
CLAUDE.md: "alliin's text, not Arbace's rules"), `doc/gate-diet/` (1) and five data files. By type (name): 46 surveys, 19 specs,
16 notes, 4 reviews, 60 others (as-built records, designs, references).

Citations by the code and records (`bin`, `test`, `tools`, `arbace`, `go`, the crops' data directories, the Makefile; the path
relative to `doc/`, `grep -F`):

| Code citations | Documents | Size |
|---|---:|---:|
| none | 14 | 0.61 MB |
| 1-3 | 14 | 0.67 MB |
| 4-10 | 24 | 0.69 MB |
| more than 10 | 93 | 17.4 MB |

- **Cited by none**: AGENDA, CORE-SURVEY (the refocus's base), js/JS-SURVEY (a crop to come), DECISION-j2g-absent-class (the
  agenda's pending decision); and IOS-REPL-SURVEY, go/KERNEL-USER-SURVEY, go/MARMOT-SURVEY, GO-FORMS-REPL-SURVEY, G2C-SURVEY,
  REPR-HASKELL-SURVEY, classes/COMPILER-NOTES, classes/NATIVE-ATTR, cpp/CC1PLUS-SURVEY, python/pytls-vendor (a vendoring record:
  it stays, by the rule of records next to vendored code).
- **Cited 1-3 times**: go/HOST-VM-SURVEY, go/JAVA-SURFACE, NAMING-SURVEY (CLAUDE.md's names), python/AFTER-PY11, go/GR8-SURVEY,
  REPR-RUST-SURVEY, go/BOX-SURVEY, go/B1-PLAN, go/GR9-SURVEY, python/PY11-PREP, go/GOI-DESIGN-REVIEW, go/JRT-SOURCES,
  classes/CONVERTER-NOTES, classes/REPR-JAVA-SUITE-SURVEY.
- **Read as data by the code** (must stay, or the code changes): doc/scheme/SPEC.md (`arbace.repr.scheme`'s spec-check),
  doc/haskell/STG-SPEC.md (`bin/hsi` spec-check), doc/cpp/SPEC.md, doc/ocaml/SPEC.md, doc/python/SPEC.md (their spec checks),
  doc/go/java-surface.edn (`bin/jrt-convert`, three steps' inputs), doc/go/java-base-coverage.edn (`bin/jrt-coverage`),
  doc/go/BUILD.md (a step's input), doc/GATE-SURVEY.md (`test/docs/claude-md-test.bash`).
- **Records cite docs as decisions**: 33 `:decided` values in `test/**/divergences*.edn` name a doc (doc/mlir/VERIFY.md 8,
  IMPORT.md 5, asm/ARM64-SURVEY.md 5, ...; `crops.score` checks the wording, not the file).

The rule (GGS16 (a)): a document stays when code, a record, CLAUDE.md, README or the agenda's open work cites it, or when it is a
vendoring record. By the measurement that keeps about 131 of the 145 and alliin's record. The rest stay only in arbace-2026, at
least the four box and UI surveys and the zero-cited histories (G2C, GO-FORMS-REPL, MARMOT, REPR-HASKELL, CC1PLUS, NATIVE-ATTR,
COMPILER-NOTES). One index, `doc/ARBACE-2026.md`, lists each with its URL at the final tag. A stricter rule (GGS16 (b): specs,
as-built notes and live surveys only, about 60 documents) would leave about 70 surveys and reviews whose decisions the code's
comments cite (`GDS6 (a)`, `JDO1 (b)`, ...); those citations would then read as arbace-2026's, like old SHAs.

### 5.2 CLAUDE.md as a short contract

Measured on next: 816 lines and 99 KB. "What this is" is 64 lines (the milestones' history, the tags, the parked lines). "Layout"
is 708 lines: `arbace/` alone about 350, `bin/gate` about 190, `bin/reap` about 47. "Records" is 20 lines, "Working conventions"
20. Most of Layout is the as-built record of the gate and the crops; it duplicates their surveys and changes with every merge, so
it drifts. `test/docs/claude-md-test.bash` (117 lines, the essential step `claude-md`) holds 40-odd of its sentences.

The outline for the fresh repository (about 120-150 lines; GGS17 (a)), the contract only:

1. **What Arbace is** (10 lines): the definitive Arbace language and the common representation (CORE-SURVEY's CRS1 (c),
   CRS2 (b)); the crops as read and print interfaces on one runtime; the long-term goal (the self-sustaining REPL down to the ISA).
2. **Where the history is** (6 lines): arbace-2026 (URL, final tag, commit, tree); its frozen branches and tags; how to read an old
   SHA (`bin/arbace-2026 show`); the rule that a cited SHA is arbace-2026's.
3. **The bootstrap** (10 lines): the seed by pin (`seed/`, release assets, `bin/seed`), stage 0, the fixpoint, TamaGo's go pinned
   (`ARBACE_GOROOT`), no host `go`, no cgo.
4. **Layout** (25-35 lines): one line per top-level directory and per family of tools, each pointing at its README or spec; no
   as-built history.
5. **The crops' contract** (10 lines): what a crop provides (a reader, a printer, its records, its REAP row, its `crops-score`
   entry, its gate fragment, its out-of-key paths), and where each is specified.
6. **The gate** (15 lines): the tiers (essential, full, nightly, weekly, oracle, clean), keys by content, the store, the heavy lock,
   who may run what (the user's rules), the commands; the mechanics in doc/GATE.md.
7. **Data outside git, by pin** (8 lines): the seeds, jdk26u, the oracle packs, the history, the corpora: each a pin in git, a
   store in the main checkout's `.tmp/`, a fetch tool.
8. **Parked and entangled** (8 lines): the box (§4.3's list, resolution deferred, and a rule that no new code may depend on
   `arbace.box.*` beyond it); the UI.
9. **Records** (12 lines): AGENDA, JOURNAL (append-only, dated, sources named), vendoring (origin, `LICENSE.md`).
10. **Working conventions** (15 lines): the Clojure reader over EDN, the tools' names, `.tmp/` for scratch, never `.claude/`,
    commit and branch rules.

The 700 lines of Layout move to a reference, `doc/LAYOUT.md` (not binding; GGS17 (a)), or stay in arbace-2026 (GGS17 (b)).
`claude-md-test.bash` is rewritten to hold the new contract's key sentences, with its negative control.

### 5.3 The journal, the agenda, README

- **The journal** starts over, as at each milestone since `arbace-inside-itself-v1`. Its first entry is the cut: arbace-2026's URL,
  the final tag, its commit and tree, the root's and the trim's commits, the rule for old SHAs, the trim's list, the proof's record.
  arbace-2026's journal (2026-12-08 to the cut) is at its final tag.
- **The agenda** is rewritten. Its "History (pointers)" names arbace-2026: the journals at its tags, its `git show` pointers
  (H17).
- **README** loses "Arbace in the box" (§4.2; one sentence pointing at arbace-2026's tags remains), its links name arbace-2026, and
  its seed section names the release asset.
- **The other projects** name Arbace by URL: kernel-demo (CLAUDE.md, README, `bin/lib/store.bash`) and ghidra-demo (also
  `bin/demo`'s `DEMO_ARBACE_URL` and `DEMO_ARBACE_REF`). An Arbace ref pinned there is an arbace-2026 commit after the cut, so
  `DEMO_ARBACE_URL` must name arbace-2026 when one is set (a line each; not this repository's change).

## 6. The freeze point

The final tag must be on a main that holds everything meant to cross. Measured on 2026-12-09 against `mac/next` `695b18534`
(`git rev-list --count mac/next..BRANCH`):

| Branch (local, or on `mac`) | Ahead of next | What | Before the cut |
|---|---:|---|---|
| window-1210 | 31 | the key window: JB1-JB4 and JB6 part 1 merged (java.base), MLS6 (`arbace.tablegen`), the test ids recorded again | lands (its gate build, then next, then main): GG1 and GG2 can join it or the next window |
| jv5-1209 | 2 | JV5 begun: `bin/javad`, javac on Arbace builds alliin's decompiler | lands, or is ported (GGS21) |
| rf14a-compiled-front | 11 | RF14a phase 3: Rust's front compiled | lands, or is ported |
| d628-2-1209 | 1 | D628-2 (a): the native provider types `new C<T>()`'s argument | lands |
| mlir2-rsqrt | 15 | 633-D22 (a): VRSQRTPS recorded and ported | lands |
| `mac/mlir2-P-print`, `mac/mlir2-Q-translate` | 2, 5 | MLIR's tier-2 printer share, translate after shared memory | land (the Mac's queue 633) |
| `mac/mlir2-M-tablegen` | 2 | MLS6 | in window-1210 |
| j2g-classlit-1206, jb1/jb2/jb3-1207, `mac/620-jb4-varhandle`, `mac/628-jb6-part1`, `mac/jb0-data-1207` | 1-5 | java.base's JB work | equivalents in window-1210 (cherry-picked): checked, then archived |
| oc-compiled-records-1206, repin-1207, `mac/rust-host-1203c`, kernel-demo-survey-1207 | 5, 4, 2, 1 | older side work | landed or archived by the user's word |
| arbace-for-java-26, arbace-for-golang | 9 (old) | the frozen branches | stay in arbace-2026, never ported |

- **Orphan histories**: `mac/queue` (1,757 commits, 66 MB, the Mac's task protocol) and `mac/oracle-packs` (47 packs, 118 MB) are
  orphan branches (`git merge-base` with next: none). They are not main's history and stay on the Mac's bare repository unchanged.
  `seeds` (§2) joins them.
- **The Mac's bare repository** `/root/arbace-mac.git` keeps its path, so the Mac's remote and SSH access do not change.
  - Its `main` and `next` are replaced once by the fresh history (a forced update, the one exception to no-force, by the user's
    word).
  - Its work branches are landed or kept in a bundle first, as the 12-09 cleanup kept `.tmp/keep/branches-1209.bundle`.
  - The Mac's own clone resets its `main` and `next`; the queue's README names the cut (GGS20).
- **Tags**: the 14 release and milestone tags and the three `archive/*` tags stay in arbace-2026. The fresh repository starts with
  none, then takes the milestone's tag after the proof (GGS2).
- **The local checkout** (GGS19 (a)) keeps `/root/arbace` and its `.tmp/` (72 GB of caches keyed by content, the gate's store, the
  executables, jdk26u's fetched tree, the corpora). The old history stays reachable, nothing is lost and nothing is moved under
  `/root`:
  - `origin` names the fresh repository and a remote `arbace-2026` names the old one, with `tagOpt --no-tags` and its tags fetched
    under `refs/remotes/arbace-2026/tags/*` so they never enter `refs/tags`;
  - the local `main` is reset to the fresh history, and the old local branches and tags are deleted after the freeze.
- **The worktrees**: `d628-2-1209`, `jv5-1209`, `next`, `rf14a-compiled-front`, `rsqrt-1209`, `window-1210`, `rust-threads-1207`
  (kept while RF14a's caches name it), `jv5-base-1a0bda6` and `queue-wt`. Each one is landed or ported, and removed after a grep
  of the caches and run scripts for its absolute path (the standing rule).

## 7. The proof

The milestone's evidence, at the trim commit of the fresh repository:

1. **The cut verified**: §1.2's clone-and-compare, recorded in the journal (the root's tree equals the final tag's).
2. **The essential gate in place** (`/root/arbace`, the shared store): the keys of the trim's unchanged inputs hit arbace-2026's
   passes (keyed by content), so it reruns only what the trim touched, plus the one gate build the trim's key move costs. This is
   the cheap check before the long one.
3. **The clean run from GitHub** (GGS22 (a)): `bin/gate --full --clean --from https://github.com/arbace/arbace.git`. That is a
   small option of `clean_launch`: the clone comes from the URL, so there are no alternates to this host's objects and no
   arbace-2026 tag. Without it the `--shared` clone would find `arbace-for-java-26-v1` and the old blobs locally and hide H1-H6.
   In it:
   - the seed is fetched by its pin (the main checkout's cache, or the mirror, or the release: `--pins` records which);
   - stage 0, the executables and javac's tool are built fresh;
   - the history is fetched by pin into `.tmp/arbace-2026.git` (H1-H4);
   - the rotation's record is complete through GGS12's list;
   - every step runs under the audit, and the record is `test/gate/clean-TAG.edn`.
4. **The scores unchanged**: `bin/reap` and `bin/crops-score --judge --strict` on the trim commit, with `test/reap/matrix.edn`
   and `test/crops/scores.edn` byte for byte the final tag's. The `:a64-box` move keeps arm64's rows. A row that does move is a
   finding to fix, not to re-record.
5. **No old read**: the clean run's `.paths` (strace) hold no path of `/root/arbace/.git` and no `refs/tags/arbace-*` lookup;
   `bin/arbace-2026 check` lists the refs it fetched, and nothing else of arbace-2026 was read.

The last clean run (`arbace-reaps-4-crops-v1`, four crops) took 39,146 s at its first try and two `--only` rounds (15,459 s,
23,095 s). With sixteen crops, GT8's compressed corpora and the rotation's subsets, this one is estimated at 1-2 nights, plus one
`--only` round.

### 7.1 The rehearsal at GG3's tag (write-ahead)

Report 653's F3 found that GG5 would be the first run of `--clean --from` and of the history readers in a clone with no history.
It would also come after the rename, which cannot be quietly undone. The user ruled F3 (a) on 2026-12-10: rehearse the readers at
GG3's tag, from a clone of `mac` with no alternates, before the rename. A reader found missing then is fixed while arbace/arbace
still exists. Queue 654 wrote this section; nothing in it has been run.

The script runs on the main host, in the main checkout. Run it after GG3's tag is on `mac` and before the user's rename. It uses no
network and makes no GitHub write. Everything it writes goes under `.tmp/worktrees/gg3-rehearsal/`. That place is under
`.tmp/worktrees/`, so the tools find the main checkout's pinned trees (jdk26u, go-whim, the toolchains, the seeds) as they do from a
worktree or the clean run's clone. `MAC_URL` is the bare repo mac's path or URL on the host.

```bash
#!/bin/bash
# GG3's rehearsal of the history readers H1-H6 (doc/GREAT-GREAT-SURVEY.md §7.1; report 653's F3 (a)); no network, no GitHub write
set -euo pipefail
: "${MAC_URL:?set MAC_URL to the path or URL of the bare repo mac on the host}"
TAG=${TAG:-arbace-2026-final}
MAIN=$(git rev-parse --show-toplevel)
R=$MAIN/.tmp/worktrees/gg3-rehearsal
chmod -R u+w "$R" 2>/dev/null || true; rm -rf "$R"; mkdir -p "$R"    # (step 6 keeps the clean run's clone: GATE_CLEAN_KEEP)
C=$(git ls-remote "$MAC_URL" "refs/tags/$TAG^{}" | cut -f1); [ -n "$C" ]          # the tag's commit, on mac

# 1. the source: the tag's commit alone (--depth 1: no old object), no tag, no alternates (--no-local: git's transport copies
#    the objects; no hard link, no objects/info/alternates). --from below names it: a clone of MAC_URL itself would bring every
#    old tag and commit, and a reader that bypassed the pins would pass there
git clone -q --no-local --bare --depth 1 --no-tags --branch "$TAG" "$MAC_URL" "$R/src.git"
test "$(git -C "$R/src.git" rev-parse HEAD)" = "$C"
test -z "$(git -C "$R/src.git" tag)"
test ! -e "$R/src.git/objects/info/alternates"
test "$(git -C "$R/src.git" rev-list --count HEAD)" = 1

# 2. the checkout the gate runs from: a clone of the source (shallow, no tag, no alternates)
git clone -q --no-local "$R/src.git" "$R/co"
cd "$R/co"
test "$(git rev-parse HEAD)" = "$C"
test -z "$(git tag)"

# 3. the old history by pin, from mac alone, into an empty store (the main checkout's repository and store not used);
#    the host's heavy lock (the clone is a main checkout of its own, whose default lock is its own .tmp's)
export ARBACE2026_REPO=$MAC_URL ARBACE2026_STORE=$R/arbace-2026.git ARBACE_HEAVY_LOCK=$MAIN/.tmp/big.lock
#    the launcher's tools on the main checkout's stage 0 (the clean run drops ARBACE_* and builds its own)
export ARBACE_HOST_EXE=$MAIN/target/seed/$(uname -m | sed 's/x86_64/amd64/; s/aarch64/arm64/')/arbace
test -x "$ARBACE_HOST_EXE"

# 4. H2: the pins, as the clean run's first step; with --oracle also the frozen jar's tag (H3's fetch by pin). A pin of
#    something else that fails (report 653: repr-python's in a worktree, MLIR's oracle packs) is reported, not decisive here:
#    the history's lines decide
for o in "" --oracle; do
  bin/gate $o --pins "$R/pins$o.edn" > "$R/pins$o.txt" 2>&1 || echo "gg3-rehearsal: bin/gate $o --pins failed; its FAILED lines:"
  grep '^pins: FAILED' "$R/pins$o.txt" || true
  if grep -q "^pins: FAILED: arbace-2026's" "$R/pins$o.txt" || ! grep -q "^pins: arbace-2026's arbace-for-java-26-v1" "$R/pins$o.txt"; then
    echo "gg3-rehearsal: FAILED: H2 (bin/gate $o --pins)"; exit 1
  fi
done
grep -q "^pins: arbace-2026's arbace-for-java-26-v4" "$R/pins--oracle.txt" || { echo "gg3-rehearsal: FAILED: H3's tag"; exit 1; }
# 5. H3, H4, H5 by hand: the jar's worktree from the store; the seed's printed-from commit; the seed's units at that commit.
#    The commit is read from its pin at run time: bin/lib/arbace2026.bash's "seed-D-printed COMMIT TREE", D the first 8 digits
#    of seed/arbace-seed-go.tar.xz.sha256 (a re-seed adds its own line). Not git log -- seed/: this clone has one commit, the tag's
bin/arbace-2026 worktree arbace-for-java-26-v4 "$R/v4"
bin/arbace-2026 worktree --remove "$R/v4"
SD=$(cut -c1-8 seed/arbace-seed-go.tar.xz.sha256)
SEEDREV=$(root=$PWD; . bin/lib/arbace2026.bash && arbace2026_pins | awk -v n="seed-$SD-printed" '$1 == n {print $2}')
printf '%s\n' "$SEEDREV" | grep -qx '[0-9a-f]\{40\}' \
  || { echo "gg3-rehearsal: FAILED: no pin seed-$SD-printed in bin/lib/arbace2026.bash (got '$SEEDREV')"; exit 1; }
bin/seed --verify --where | tee "$R/seed-where.txt"
grep -q " is $SEEDREV, its tree " "$R/seed-where.txt" \
  || { echo "gg3-rehearsal: FAILED: H4: the seed's SEED.edn does not name the pinned $SEEDREV"; exit 1; }
bin/gate-unit-keys seed-units "$SEEDREV" --out "$R/seed-units"

# 6. H1 and H6: the clean run of the readers' steps from the source, audited, with javac's tool and the executables built fresh.
#    --only needs a record to merge into: an empty one, untracked, under a tag of its own. The rotation's check runs, and an
#    incomplete record is let through (GATE_CLEAN_ROTATION=0): H9 is GG5's, its list written at the tag. Nothing is published
#    The clone is kept (GATE_CLEAN_KEEP=1), for step 7: bin/gate-tests writes each test's output into the clone's
#    TMPDIR, not into the step's log; its status is read after step 7's H6 check, which names a missing fixture
printf '{:tag "gg3-rehearsal" :runs [] :steps []}\n' > test/gate/clean-gg3-rehearsal.edn
ST=0
env GATE_CLEAN_PUBLISH=0 GATE_CLEAN_ROTATION=0 GATE_CLEAN_KEEP=1 \
  bin/gate --full --clean --tag gg3-rehearsal --from "$R/src.git" \
    --only repr-java,repr-java-roundtrip.baseline,repr-java-parse.baseline,repr-java-attr.baseline,repr-java-nojavac.baseline,javac-verify,repr-clojure,gate-tests \
  || ST=$?

# 7. what was read of the old history: the store holds the pins this rehearsal fetched, and H6's cases 6 and 14 ran on their
#    fixtures. A missing fixture is heavy-lock-test's "FAIL 6: no fixture ..." (or "FAIL 14: ..."), in the test's own log,
#    TMPDIR/gate-tests.heavy-lock-test.bash.log (the clean run's TMPDIR, the clone's .tmp/tmp), which the step's log,
#    gate/gate-tests.log, repeats only on a failure. The pass lines are required too, so a case that ran nothing cannot pass
L=.tmp/gate-clean/$C.logs/gate
HL=.tmp/gate-clean/$C/.tmp/tmp/gate-tests.heavy-lock-test.bash.log
if grep -a -h '^FAIL \(6\|14\)[a-d]*:' "$HL" "$L/gate-tests.log" 2>/dev/null; then echo "gg3-rehearsal: FAILED: H6 (above)"; exit 1; fi
[ "$ST" = 0 ] || { echo "gg3-rehearsal: FAILED: step 6, bin/gate --clean exited $ST (its logs: $L)"; exit 1; }
bin/arbace-2026 check
grep -q '^gate-tests: heavy-lock-test.bash passed' "$L/gate-tests.log" \
  || { echo "gg3-rehearsal: FAILED: H6: no pass of heavy-lock-test.bash in $L/gate-tests.log"; exit 1; }
for c in 6a 6b 6c 6d 14; do
  grep -q "^ok   $c: " "$HL" || { echo "gg3-rehearsal: FAILED: H6: no 'ok   $c:' line in $HL"; exit 1; }
done
echo "gg3-rehearsal: passed at $C (the clean run's clone kept: .tmp/gate-clean/$C; removed by the next rehearsal)"
```

The steps of step 6, from `test/gate/steps.edn`'s commands at queue 654's head; queue 654's scratch planner (`bin/gate --full
--plan`'s planner, `gate.plan` in mode `full`) lists each as a check. The time of each is its wall time in the last clean run's
record, `test/gate/clean-arbace-reaps-4-crops-v1.edn` (2026-11-06).

| Step (`--only`) | Command | Reader | Clean wall |
|---|---|---|---:|
| `repr-java` | `bin/repr-java check` | H1 (`bin/lib/repr-java/check`, `frozen_clojure`) | 186 s |
| `repr-java-roundtrip.baseline` | `bin/repr-java roundtrip --corpus baseline --text` | H1 (`bin/lib/repr-java/roundtrip`) | 201 s |
| `repr-java-parse.baseline` | `bin/repr-java parse-check --corpus baseline` | H1 (`bin/lib/repr-java/parse-check`) | 3 s |
| `repr-java-attr.baseline` | `bin/repr-java attr-check --corpus baseline` | H1 (`bin/lib/repr-java/front-check`; front-check's own `baseline` part left the table with GDS30 (a), attr-check makes its reads) | 102 s |
| `repr-java-nojavac.baseline` | `bin/repr-java nojavac-check --corpus baseline` | H1 (`front-check --no-javac`) | 89 s |
| `javac-verify` | `bin/javac-vendor verify` | H1 (`bin/javac-vendor`'s `classes baseline`) | 237 s |
| `repr-clojure` | `bin/repr-clojure check`, `--suite`, `--roundtrip` | H1 (`bin/lib/repr-clojure/check`) | 95 s |
| `gate-tests` | `bin/gate-tests` | H6 (`heavy-lock-test`'s cases 6 and 14 on their fixtures); GG2's `arbace2026-test` and GG1's `seed-fetch-test` beside | 562 s |

The builds come first. These figures are from the journal, not from the 2026-11-06 record, whose builds came before the build in
bounded steps:
- stage 0 from the fetched seed: 598 s (2026-12-09);
- the executables: 6,764 s at `7ba74610`, 13,179 s at `be3d7933`;
- javac's tool: 8,076 s to 11,919 s.

With the checks' 1,475 s, the run is about 4.7 h, and at most about 7.5 h. Steps 4 and 5 take minutes: the pins took 13 s in that
record, `--verify --where` 23 s in GG1's proof, and the fetches are local. Two steps are heavy, at 33 GiB each: the executables and
javac's tool. They wait for the host's big lock. **Disk: not measured.** No clean record gives one. The gate holds its floor
(`GATE_DISK_FLOOR`, 25 GiB) before each step, and Go's cache is capped at 40 GiB, so plan on 65 GiB free (an estimate).

What failing looks like:
- **H1, a reader that bypasses the pins.** The step fails on git's own error, an unknown revision or tag. The clone has no tag and
  no old object, so nothing of the old history can be found there.
- **H1, a fetch by pin that fails.** The step fails with `frozen_clojure`'s "the frozen clojure/ comes from arbace-2026's
  arbace-for-java-26-v1, which no place serves: ...", or with its digest check ("is not the pinned tree").
- **H2.** `pins: FAILED: arbace-2026's arbace-for-java-26-v1: ...`, or no `pins: arbace-2026's` line at all (a `--pins` that still
  reads the local tag).
- **H3.** `pins: FAILED: arbace-2026's arbace-for-java-26-v4`, or `bin/arbace-2026 worktree` refuses.
- **H4.** `--verify --where` prints "no worktree of a53c2f839..., here or in arbace-2026's history".
- **H5.** `seed-units: ...: neither here nor in arbace-2026's history`.
- **H6.** `gate-tests` fails, and step 7 prints heavy-lock-test's `FAIL 6: no fixture test/gate/fixtures/heavy-lock-903b053e4 ...`
  (or `FAIL 14: no fixture ...-f9374cfdf ...`) from the test's own log, `.tmp/gate-clean/C/.tmp/tmp/gate-tests.heavy-lock-test.bash.log`
  (GGS11's fixtures made a missing old version a failure; the skip line, "not in this clone", is gone). On a pass step 7 still
  requires the `ok   6a:` to `ok   6d:` and `ok   14:` lines there, so a case that ran nothing fails the rehearsal.
- **H5's commit.** Step 5 prints "no pin seed-D-printed" when `bin/lib/arbace2026.bash` has no line for the seed's digest (a
  re-seed that did not add its pin), and H4 fails when `--verify --where` names another commit than the pin.
- **Any step.** The audit's `UNDECLARED`: a read of the checkout outside the step's declared inputs.

A step that fails names its log, `.tmp/gate-clean/C.logs/gate/STEP.log`. A fix is a commit on main. GG3's tag then moves to the fix
before anything is pushed to GitHub, and the rehearsal runs again.

### 7.2 The shorter proof (the user, 2026-12-14)

The user asked for no redundant or unnecessary tests and started GG3 in this form. It replaces the parts of §7 and §7.1 it names:
- **The rehearsal** is §7.1's steps 1 to 5 and one call of `frozen_clojure` in the clone without history, in place of step 6's builds and
  eight checks (5 to 8 hours): all seven H1 steps read the old history through that one function, and H6's fixtures are files of the
  tree, whose test passed on 2026-12-14.
- **No essential gate in place before the clean run** (§7's point 2): the clean run runs its steps, and the trim's move of `gate_key` would
  cost a build of its own.
- **No gate at the tag's tree.** The gate passed at `38733c65b`; after it came the gate's own tests and their tables and documents. The two
  steps these key, claude-md and crops-score, passed by hand.
- **The clean run's length** (§7's estimate of 1-2 nights, and the evaluation brief's 2 to 3) is too short: `bin/gate --full --costs` sums
  38 hours over the 370 measured of 599 steps and parts. The rotation's record is incomplete (`bin/gate --rotation-status`: 173 parts; no
  nightly run since about 2026-11-20), so the run needs `GATE_CLEAN_ROTATION=0` or `GATE_CLEAN_WHOLE=1`: the user's decision at GG5.

## 8. The plan

| Milestone | Work | Exit criteria | Days |
|---|---|---|---|
| **GG1 the seeds out** (in arbace/arbace) | `bin/seed` `--fetch`, `--published`, `--mirror`, lazy `go_check`; `seed/*.url`; the cache and its `caches.edn` row; `seed-go.bash`'s committed-path rule; `version.bash`'s and `fresh.bash`'s describe `--match 'arbace-*'`; `audit.ae`'s `:stage0` reads; `gate-unit-keys` by pin; `seed-make-test` and `host-seed-test` updated, a fetch test with a fake URL and a tampered archive as the negative control; the release `seed-c8aea390` and the `seeds` mirror (the user's GitHub write); the archive removed from the tree | in a clone with no archive: `bin/seed --check`, `--build` (fetched from the mirror, then from GitHub with the mirror hidden), `--kept` and `--link` with no network; `ARBACE_SEED_OFFLINE=1` with and without a cache; a wrong archive refused; the essential gate passes; `--verify` at the night of the key window (optional: three Go-hosted builds) | 1.5-2 |
| **GG2 the history by pin** (same key window) | `bin/lib/arbace2026.bash`, `bin/arbace-2026 fetch\|check\|show`, the pins (v1, v4, the seed's commit; the final tag's in GG4's trim, §3.2); `frozen_clojure`, `frozen_jar`, `--verify`, `--pins` on it; `heavy-lock-test`'s two fixtures; the rotation list read by `plan_inputs` and `rotation_check`; `bin/gate --clean --from URL`; the caches row | in a scratch clone with the old tags deleted and no alternates (`git clone --no-local --no-tags`): the seven H1 steps' baseline parts and `--pins` pass on a fetched tree (from `/root/arbace` as `ARBACE2026_REPO`; from GitHub after the rename); a wrong tree id refused; `heavy-lock-test` runs cases 6 and 14 | 1.5-2.5 |
| **GG3 the freeze** | §6's branches landed or archived (§8.1: kernel-demo-survey-1207's survey landed alone, the host's (c); the six bundled then deleted from `mac`, F4 (a)); the Mac's queue paused (a task naming the cut); window-1210's gate; next to main; the final tag; then the history readers rehearsed at the tag from a history-less clone of `mac` (§7.1, F3 (a)) | main holds every branch meant to cross; `bin/reap`, `crops-score --judge --strict`, `records-check` 0 problems on main; the essential gate passed at the tag's tree; §7.1's rehearsal passed before the rename (a missed reader fixed and the rehearsal run again) | 1-3 (most of it is the branches' own work) |
| **GG4 the cut** | the user: the rename and the empty repository; the seed published again in it; the root by `commit-tree` (§1.2); the trim (§4.2), with `arbace-2026-final`'s pin added to `bin/lib/arbace2026.bash` and its fourth place (`https://github.com/arbace/arbace`) dropped (§3.2's trim edit, queue 654): removals, the `:a64-box` move, the forced edits (steps, Makefile, LICENSE.md, caches rows), the docs (§5.1, the index), CLAUDE.md (§5.2) with `claude-md-test.bash`, the journal and agenda (§5.3), README's links; the local checkout and the Mac's bare repository retargeted (GGS19, GGS20) | §1.2's verification passes in a clone of the new repository; `make check-makefile`, `bin/markers-check`, `test/docs/claude-md-test.bash` (and its control), `bin/records-check` pass at the trim commit | 2-3 |
| **GG5 the proof** | §7: the essential gate in place, then `bin/gate --full --clean --from` the new repository, `--only` rounds as needed | §7's five points; the record `test/gate/clean-TAG.edn` committed; the milestone's tag on the proved commit (GGS2) | 1 (work) + 2-3 nights |
| **GG6 after the cut** | branches ported (GGS21); the old worktrees removed; the demos' URLs; the old local refs deleted; `git gc` of the local repository (optional) | no branch of arbace-2026's history in `refs/heads` or `refs/tags`; the Mac's clone on the new history | 0.5-1 |
| **Total** | | | **about 7.5-12.5 working days, 3-4 nights** (about 6-10 elapsed with GG1 and GG2 in parallel) |

GG1 and GG2 are independent of each other but share `gate_key` (`bin/seed`, `bin/lib/{seed-go,version,tools,frozen}.bash`).
Done together in one key window, window-1210's or the next, they cost one gate build. GG3 follows them. GG4's trim moves
`gate_key` again (§4.2's keyed rows); its gate build is GG5's. With GGS13 (b) the trim is key-neutral and that build is saved, but
the keyed box-only code stays for later.

What the user gets: a repository of about 100 MB with two commits, whose root is provably arbace-2026's last state; a CLAUDE.md that
fits in one reading; a clone anywhere that builds and passes its gate with the seed, jdk26u, the oracle packs and the old history
all fetched by pin.

### 8.1 GG3's branches: the bundle and the deletions (write-ahead, not run)

The user ruled F4 (a) on 2026-12-10 for the six branches with no home (report 653, §2):
- `kernel-demo-survey-1207` lands before the tag. It is doc only and moves no key, and the kernel demo continues after the cut.
- The other five go into one bundle, like `.tmp/keep/branches-1209.bundle`. Then they are deleted from `mac`.

Queue 654 tried the merge of `kernel-demo-survey-1207` onto next. It conflicts in `doc/JOURNAL.md` alone: the branch appends to the
journal that started over at `arbace-reaps-15-crops-v1`. `doc/KERNEL-DEMO-SURVEY.md` itself merges cleanly. The host decided (c) on
2026-12-10:
- `doc/KERNEL-DEMO-SURVEY.md` lands alone, byte for byte from `5813d4821` (queue 655, on `gg3-prep-1210`);
- the host appends a new dated entry to next's journal that summarizes the branch's 2026-12-07 entry and names `5813d4821`, so the
  journal's dates stay in order;
- the branch then joins the bundle, its journal commit kept there: six branches, not five.

The host runs the commands below at GG3, in the main checkout, after the six tips are compared with the ones listed here.
Queues 654 and 655 ran none of them.

| Branch on `mac` | Tip (2026-12-10) | Not in next | What |
|---|---|---:|---|
| `oc-compiled-records-1206` | `e31142aae` | 5 | the oc-compiled chain's native compiled records, "the user's archive" |
| `repin-1207` | `c51776246` | 4 | the 12-07 re-pin, superseded by the 12-10 pins |
| `rust-host-1203c` | `a499435f1` | 2 | ruled archived 2026-12-09 |
| `jb0-data-1207` | `48dce3f72` | 1 | JB0's measurement data (an orphan commit) |
| `jv8-inputs` | `4bf4cb946` | 1 | queue 634's class-file corpora (an orphan commit) |
| `kernel-demo-survey-1207` | `5813d4821` | 1 | the kernel-demo survey: its survey file landed alone (queue 655), its journal entry summarized in a new entry of next's journal |

```bash
# GG3, in the main checkout, at GG3's tag, before the rename: the six branches kept in a bundle, then deleted from mac
set -euo pipefail
B=.tmp/keep/branches-gg3.bundle
BR="oc-compiled-records-1206 repin-1207 rust-host-1203c jb0-data-1207 jv8-inputs kernel-demo-survey-1207"
git fetch mac $(for b in $BR; do echo "+refs/heads/$b:refs/remotes/mac/$b"; done)
for b in $BR; do git rev-parse "refs/remotes/mac/$b"; done        # compare with the table's tips before going on
# self-contained but for the tag's history: the prerequisite is the tag's commit (the four with a parent fork from next)
git bundle create "$B" $(for b in $BR; do echo "refs/remotes/mac/$b"; done) ^arbace-2026-final
git bundle verify "$B"
git bundle list-heads "$B"                                       # six heads, the tips above
for b in $BR; do echo "$b $(git rev-parse "refs/remotes/mac/$b")"; done >> .tmp/keep/deleted-branches-gg3.txt
# the deletions, each only if mac's tip is still the bundled one
for b in $BR; do git push mac --force-with-lease="refs/heads/$b:$(git rev-parse "refs/remotes/mac/$b")" ":refs/heads/$b"; done
for b in $BR; do git show-ref -q --verify "refs/heads/$b" && git branch -D "$b"; done; true   # the local ones, where they exist
```

After the cut, `git bundle verify` needs the prerequisite. It is arbace-2026's `arbace-2026-final`, reachable from the local
remote `arbace-2026` (GGS19 (a)) or fetched by `bin/arbace-2026 fetch` (GG2).

## 9. Proposals for the user's decisions

- **GGS1, the cut's shape.** **(a) the root is the final tag's tree by `commit-tree`; the trim is one second commit, whose message
  lists the removals** (recommended: one diff from arbace-2026's last state, the gate's subject); (b) the trim split into a
  removal commit and a documents commit (the first may not pass the gate alone: the `:a64-box` corpus and the Makefile need their
  edits); (c) the root already trimmed (loses the byte-for-byte root).
- **GGS2, the tags.** arbace-2026's final tag: **(a) `arbace-2026-final`** (recommended: names the repository's end); (b)
  `arbace-great-great-v1` in arbace-2026; (c) none (the commit alone). The fresh repository's first tag, on the proved trim commit:
  **the milestone's, `arbace-great-great-v1`** (recommended), so `git describe` names versions from it.
- **GGS3, the releases' layout.** **(a) one release per seed, tag `seed-<id8>`, asset `arbace-seed-go.tar.xz`** (recommended:
  immutable per seed, URLs by rule); (b) one release `seeds` holding every seed as `arbace-seed-go-<SHA256>.tar.xz` (edits
  forever, no immutability); (c) a repository of releases only (arbace/seeds): stable across any future cut and no tags in
  Arbace's repository, but it revisits the decided "release assets of arbace/arbace".
- **GGS4, where git keeps the place.** **(a) `seed/arbace-seed-go.tar.xz.url`, lines tried in order** (recommended: the pin file
  unchanged for its five readers); (b) a comment in the `.sha256` (breaks `cut -d' ' -f1`); (c) no file, the URL derived from the
  pin by rule (the decision says git keeps where to fetch it).
- **GGS5, the fetch order and the offline case.** **(a) `ARBACE_SEED_GO`, the main checkout's cache, the Mac's `seeds` mirror,
  then GitHub; `ARBACE_SEED_OFFLINE=1` never fetches** (recommended: the Mac and this host need no GitHub; the same mechanism as
  the oracle packs); (b) cache and GitHub only.
- **GGS6, the gate.** **(a) the `seed` step checks the pin and a cached archive and fetches nothing; `stage0` fetches on a build;
  `bin/gate --pins` fetches and checks** (recommended: a kept stage 0 never downloads); (b) the `seed` step always fetches.
- **GGS7, the describe.** **(a) `git describe --tags --match 'arbace-*'`** (recommended: only milestone tags name versions); (b)
  `--exclude 'seed-*'`; (c) nothing, with GGS3 (c).
- **GGS8, which seeds become assets.** **(a) the current one, and each later one** (recommended); (b) all 34 (478 MB), so
  `gate-unit-keys seed-units` and old checkouts' builds work anywhere; (c) the seeds at tags.
- **GGS9, publishing.** **(a) `--make` caches and pins, prints the `gh release` and mirror commands, and `bin/seed --published`
  guards every push to origin, the night's included** (recommended: no script writes to GitHub); (b) `--make` uploads.
- **GGS10, the history in a fresh clone.** **(a) `bin/arbace-2026 fetch|check|show`, pinned commits and tree ids, a shallow fetch
  into the main checkout's `.tmp/arbace-2026.git`, as jdk26u** (recommended: one mechanism for H1-H5, offline once fetched); (b)
  the frozen `clojure/` vendored as a pinned 0.87 MB tar.xz, the jar and `--verify` left to arbace-2026's checkout; (c) nothing:
  this host's local objects serve (fails the proof and any other host).
- **GGS11, small history reads.** **(a) `heavy-lock-test`'s two old versions vendored as fixtures; `pass-write-test`,
  `audited-marker-test` and `plan-check --base` keep a REV argument (fresh history, or GGS10's store)** (recommended); (b) cases 6
  and 14 dropped.
- **GGS12, the rotation across the cut.** **(a) `test/gate/ancestors-arbace-2026.txt`, the store's rotation-run commits that are
  ancestors of the final tag (15 today), added to `git rev-list HEAD` by `plan_inputs` and `rotation_check`** (recommended: the
  passes are keyed by content and the trees are equal, so they count honestly); (b) the rotation restarts: the proof waits seven
  nights, or runs `GATE_CLEAN_WHOLE=1` (every part whole: much longer); (c) the planner asks GGS10 for the old ancestors.
- **GGS13, the trim.** **(a) §4.2 whole: the box's trees, scripts, records, tools and surveys, and the box-only code in keyed
  files, in the trim; the seven arm64 `.s` moved to `test/asm/`** (recommended: the proof's fresh build pays the key move); (b)
  only the unkeyed part, the keyed box-only code deferred with the entangled; (c) only `box/` and `bin/box-*`.
- **GGS14, the entangled box.** **(a) §4.3's list recorded in CLAUDE.md as "entangled, deferred", with the rule that no new code
  depends on `arbace.box.*` or `tamago/` beyond it** (recommended); (b) recorded in this survey only.
- **GGS15, harnesses in no gate step.** **(a) kept** (recommended: the refocus prunes with the core's design); (b) `j2g-check`,
  `j2g-evalproof` with `test/j2g/eval` leave with the box.
- **GGS16, the documents.** **(a) a document stays when code, a record, CLAUDE.md, README or the agenda's open work cites it, or it
  is a vendoring record; the rest in arbace-2026, listed in `doc/ARBACE-2026.md`** (recommended: about 131 of 145 stay); (b) specs,
  as-built notes and live surveys only (about 60; comments' decision citations then read as arbace-2026's); (c) every document
  stays.
- **GGS17, CLAUDE.md.** **(a) the contract of §5.2 (about 120-150 lines) with its detail moved to `doc/LAYOUT.md`, not binding**
  (recommended); (b) the contract alone, the detail in arbace-2026; (c) unchanged. In each case `claude-md-test.bash` is rewritten
  with it.
- **GGS18, the journal and the agenda.** **(a) the journal starts over with the cut's entry (§5.3); the agenda rewritten**
  (recommended, as at every milestone); (b) the journal carried over.
- **GGS19, this host's checkout.** **(a) in place: `/root/arbace` and its `.tmp/` kept; `origin` the fresh repository; a remote
  `arbace-2026` with no tags in `refs/tags`; the old local refs deleted after GG6** (recommended: the caches' absolute paths, the
  worktrees and the demos keep working); (b) a fresh clone in a new directory (moves under `/root`: the user's word, and every cache
  naming `/root/arbace`).
- **GGS20, the Mac's bare repository.** **(a) same path; `main` and `next` force-updated once to the fresh history; work branches
  landed or bundled first; `queue`, `oracle-packs`, `seeds` unchanged** (recommended); (b) a new bare repository beside it.
- **GGS21, porting a branch.** **(a) `git rebase --onto ROOT arbace-2026-final BRANCH`**, exact because the trees are equal; a
  branch older than the final tag is first merged forward in arbace-2026 (recommended); (b) a graft (`git replace --graft ROOT
  arbace-2026-final`) in a porting clone only, never in `/root/arbace`, as it would hide the history readers.
- **GGS22, the proof.** **(a) `bin/gate --full --clean --from` the new GitHub repository, then `bin/reap` and `crops-score
  --judge --strict` equal to the final tag's** (recommended: no alternates, no old tags); (b) the local `--shared` clean run after
  deleting the old refs (alternates still serve the old objects: H6 would pass falsely); (c) the essential and full tiers keyed,
  no clean run (the user's 15-crops precedent; weaker for a cut whose risk is exactly what a fresh clone lacks).
- **GGS23, when.** **(a) GG1-GG2 as light day work now, in the next key window; GG3-GG5 after MLIR's 100 and JV5 land** (the
  user's order: the crops, the kernel-demo, then the milestone) (recommended); (b) GG1-GG6 now, before the crops; (c) GG1 alone now
  (decided "before the great-great milestone"), the rest later.
- **GGS24, other data outside git.** **(a) the oracle packs stay on the `oracle-packs` mirror and the main checkout's store; the
  proof runs on this host** (recommended now); (b) the packs as release assets too, with GG1's fetch code made one library for
  seeds and packs (a later change).

## 10. Risks

- **R1 A reader missed.** This host masks missing history: the local tags, and the alternates of a `--shared` clone. Only a clone
  from GitHub shows a missed one (GGS22 (a)), and §7's fifth point checks the clean run's paths.
- **R2 GitHub's availability.** A release download failing blocks a host with no cache. The mirror on the Mac's bare repository
  and the cache cover this host and the Mac.
- **R3 The clean run's length** on sixteen crops (1-2 nights, estimated) and its fix rounds. The rotation list (GGS12) avoids
  `GATE_CLEAN_WHOLE=1`.
- **R4 Drift during the freeze.** Branches landing after the final tag must be ported (GGS21). A short freeze, and the Mac's queue
  paused, keep that small.
- **R5 The name taken.** Once the fresh repository holds `arbace`, links to `arbace/arbace/tree/OLD-TAG` and the demos' pinned
  refs stop resolving. The trim rewrites the repository's own links (30), and the demos change by a line each.
- **R6 The describe moves.** Builds of the same tree have another version string in each repository. Keys do not hash it, and
  `--verify` sets the seed's own map for its commit only; no comparison crosses repositories.
- **R7 Entanglement grows** before it is resolved. GGS14 (a)'s rule holds it.

## 11. Not measured

- The fresh repository's pack exactly (a pack of the trimmed tree was not made: §4.5's figure subtracts sizes from the next
  head's).
- The clean run's time with sixteen crops; whether GT8's rotation lists complete before the proof.
- Whether the Mac VM reaches GitHub; whether the account has GitHub's immutable releases.
- The doc triage beyond `grep`: each document's "stays" was not read for live content, beyond the four uncited ones named.
- A run of anything: no probe of `frozen_clojure` without the tag was made (the failure is read from the code: its message).

## As built: GG1

The seed out of git (§2.2; GGS3-GGS9 (a), 2026-12-09), on the branch `gg12-1209` (from `mac/next`), in one key window with GG2.

- **The places.** `seed/arbace-seed-go.tar.xz` is removed from the tree (and ignored, `.gitignore`); beside the unchanged pin
  `seed/arbace-seed-go.tar.xz.sha256`, `seed/arbace-seed-go.tar.xz.url` lists the places in order: `mirror mac seeds
  arbace-seed-go/SHA256.tar.xz` (the main checkout's remote `mac`, its orphan branch `seeds`, the file on it: §2.2's `NAME/SHA256.tar.xz`
  layout, so the sample line's bare `SHA256.tar.xz` became `arbace-seed-go/SHA256.tar.xz`), then
  `https://github.com/arbace/arbace/releases/download/seed-c8aea390/arbace-seed-go.tar.xz` and the same under `arbace-2026`. A line is
  checked by `bin/seed --check`: a mirror line's path names the pin's SHA-256, a URL names it or `/seed-ID8/`; other forms fail.
- **The fetch** (`bin/lib/seed-go.bash`'s `seed_go_archive --fetch`): `ARBACE_SEED_GO` (checked against its own `.sha256` when it
  has one, else the pin), else the main checkout's `.tmp/seeds/SHA256.tar.xz` (`ARBACE_SEED_CACHE`; the main checkout as
  `bin/lib/jdk26u.bash` finds it), else each place in turn under a flock on `.tmp/seeds/.lock`, into a `.part` file, its SHA-256
  checked (another's discarded, said on stderr), then renamed. The mirror line is served from `.tmp/seeds/mirror.git`, a bare
  repository fetching `seeds` from the remote's URL (`ARBACE_SEED_MIRROR` names another repository: the fresh clone's case, which
  has no `mac` remote), `git cat-file blob`. URLs by `curl -fsSL`. `ARBACE_SEED_OFFLINE=1` fetches nothing and fails with no
  cached seed, naming the cache path and the places.
- **bin/seed.** `--check` (the gate's `seed` step) checks the pin's form, the places' form and the archive when it is cached or
  named, fetching nothing ("pinned; its places 3 (...); not in the cache ..." otherwise, the summary's `pinned`); `--check
  --fetch` and `--fetch` fetch (an `ARBACE_SEED_GO` file is copied into the cache); `--build` fetches only when it builds, so a
  kept stage 0 never downloads; `--kept` and `--link` compare the pins line alone; `--make` without ARCHIVE packs into the cache,
  writes the pin and the places (the old lines with the new SHA-256 and id) and prints the publishing commands, refusing the
  tree's old path as ARCHIVE; `--publish-commands` prints them for the current pin (the release's `--target` is the commit that
  added the pin, `git log -S`, the notes name the printed-from commit), runs none; `--mirror [--push]` commits the cached seed as
  `arbace-seed-go/SHA256.tar.xz` on `seeds` (hash-object, mktree, commit-tree, as `bin/oracle-records mirror`) and pushes it to
  the remote (never a github.com one); `--published` requires every mirror line to hold the pinned bytes and one URL to answer
  (`curl -fsIL`); `--verify [REV] [--where]` fetches the seed and takes REV from this repository or, absent, from GG2's store
  (`--where`: the worktree made and named, nothing built).
- **Readers.** `bin/lib/host.bash` names the seed by its pin (no archive needed to find a kept stage 0); `bin/gate --pins` runs
  `bin/seed --check --fetch` (the record's `:seed`); `bin/gate-unit-keys seed-units REV` reads the archive from REV's tree when it
  holds one, else fetches by REV's pin and places (`ARBACE_SEED_PIN`, `ARBACE_SEED_URLS`); `bin/night` runs `bin/seed --published`
  before a push to a GitHub remote (GGS9: origin's main never pins a seed nobody can fetch).
- **The describe** (GGS7): `--match 'arbace-*'` in `bin/lib/version.bash`, `bin/lib/fresh.bash` and `bin/oi`, and
  `%(describe:tags,match=arbace-*)` in VERSION's export-subst: a `seed-c8aea390` tag at HEAD leaves the version alone (checked).
- **Keys and the audit.** `bin/seed` and `bin/lib/{seed-go,host,version,fresh}.bash` are in `gate_key`: the window's one gate
  build. The audit's `:stage0` reads name the places file in place of the archive (the cache is under `.tmp/`, scratch to the audit);
  the `:stage0` identity is unchanged (the pin, Go's pin, `bin/seed`, `bin/lib/seed-go.bash`): the places are a hint, not the trust.
  `test/gate/caches.edn`: `.tmp/seeds` and `.tmp/seed-release` (`:where :main`, `:keep`).
- **The mirror** (allowed: the Mac's bare repository): `seeds` created on `/root/arbace-mac.git` at `35948d8ca`, one commit,
  `arbace-seed-go/c8aea390....tar.xz` (46,786,924 bytes). The release is not made (GGS9: the user's GitHub write); until it is,
  `bin/seed --published` fails on its URL line and `bin/night` holds its pushes to GitHub.
- **Tests.** `test/gate/seed-fetch-test.bash` (new; on a fabricated checkout and seed, file:// places and a fabricated mirror: 19
  cases, among them a tampered archive at the first place discarded, the negative control, only tampered places refused with
  nothing cached, the offline refusal, `--kept` and a kept `--build` with no archive anywhere, `--published` with and without the
  mirror and a URL); `seed-make-test` (the pack into the cache, the pin and places written, the commands printed);
  `host-seed-test` (case 11, the pin alone).

## As built: GG2

The old history by pin (§3.2; GGS10-GGS12 (a), 2026-12-09), same branch.

- **The resolver** `bin/lib/arbace2026.bash`: `ARBACE2026_URL=https://github.com/arbace/arbace-2026`; the places in order `main`
  (the main checkout's own repository, when it holds the commit), `mac` (its remote), the URL and, until the rename,
  `https://github.com/arbace/arbace` (§3.2's "until the rename, arbace-2026 is today's repository");
  `ARBACE2026_REPO` makes one place, `ARBACE2026_OFFLINE=1` skips the URLs. The pins, `NAME COMMIT TREE`:
  `arbace-for-java-26-v1 38a652de9 91a501a6a`, `arbace-for-java-26-v4 d83d62840 6e74d8ce3`, `seed-c8aea390-printed a53c2f839
  56e9040a5` (`arbace-2026-final` waits for GG3's tag). The store: the main checkout's `.tmp/arbace-2026.git`
  (`ARBACE2026_STORE`), bare, each commit fetched `--depth 1 --no-tags` under a flock, its tree id checked, kept under
  `refs/pins/`. `v4` is not on the mac mirror (it serves v1 and `a53c2f83`): `main` serves it here, GitHub elsewhere.
- **The tool** `bin/arbace-2026`: `fetch [REF...]`, `check [REF...]`, `show REV:PATH`, `path`, `worktree REF DIR | --remove DIR`,
  `ancestors [--write]`, `test` (15 cases on a fabricated repository, `test/gate/arbace2026-test.bash` in `gate-tests`).
- **Readers.** H1 `frozen_clojure` archives `clojure/` from the store's commit (the `.rev` and digest checks unchanged); H2
  `bin/gate --pins` fetches and checks v1 (and v4 with `--oracle` and no `FROZEN_JAR`), its `:frozen-tree` the pinned commit; H3
  `frozen_jar` takes the main checkout's pinned jar when this checkout has none, else builds from a worktree of the store's commit
  for a pinned tag (another tag from this repository); H4 `bin/seed --verify`; H5 `bin/gate-unit-keys seed-units`; H6
  `heavy-lock-test` reads `test/gate/fixtures/heavy-lock-903b053e4` and `-f9374cfdf` (byte for byte the files at those commits;
  a missing fixture now fails the test where it was skipped); H9 `test/gate/ancestors-arbace-2026.txt` (15 commits, written by
  `bin/arbace-2026 ancestors --write`: the store's rotation-run commits that are ancestors of HEAD) appended by `plan_inputs` and
  `rotation_check` to `git rev-list HEAD`; H10 `bin/gate --clean --from URL`, a clone from URL without `--shared`.
- **Keys.** `bin/lib/arbace2026.bash` is out of `gate_key`, `gate_rest_key`, the javac keys and the audit's `:gate`, `:javac`,
  `:prog` and `:javac-prog` (as `jdk26u.bash`), and implicit to the audit with the ancestors list (its pins are its content).
  `bin/lib/{tools,frozen,gate-run}.bash` and `bin/gate` move their keys as before. `test/gate/caches.edn`: `.tmp/arbace-2026.git*`.

The proof (a `git clone --no-local --depth 1 --no-tags` of the branch into `.tmp/gg12-fresh/clone`: one commit, no tag, no
alternates, its own `.tmp/` as its main checkout) is in the branch's report and the journal's entry.

## 12. Sources

- Arbace at `mac/next` `695b18534` (2026-12-09), worktree `.tmp/worktrees/ggm-survey-1209`: CLAUDE.md; doc/AGENDA.md, doc/JOURNAL.md
  ("the seeds move out of git to release assets", 2026-12-09); doc/CORE-SURVEY.md ("Decided"); doc/IOS-REPL-SURVEY.md;
  doc/GATE-DIET-SURVEY.md, doc/JDK-OPTIONAL-SURVEY.md, doc/STANDALONE-SURVEY.md (form); `bin/seed`, `bin/lib/{seed-go,host,tools,
  frozen,version,fresh,jdk26u,gate-run,javac-key}.bash`, `bin/gate`, `bin/arbace-go` (`gate_key`), `bin/oracle-records`,
  `bin/gate-unit-keys`, `bin/pyi`, `bin/jrt-convert`, `bin/goi`, `bin/repr-go`, `bin/repr-asm`, `bin/generated-check`,
  `bin/tamago-vendor`; `test/gate/{steps,loads,caches}.edn`, `test/gate/crops/*.edn`, `test/gate/plan.ae`, `test/gate/audit.ae`,
  `test/gate/{heavy-lock,pass-write,seed-make}-test.bash`, `test/java/audited-marker-test.bash`, `test/docs/claude-md-test.bash`,
  `test/asm/corpora.edn`, `test/asm/roundtrip-results-arm64.edn`, `test/crops/{score.ae,crops.edn,independence.edn}`,
  `test/frozen-clojure.sha256`, `test/oracle/frozen-jar.sha256`; `arbace/box.ae`, `arbace/box/*.ae`, `arbace/repr/go/{load,parse,
  syntax}.ae`, `arbace/go/{gc,escape}.ae`, `arbace/lang/RT.ae`, `arbace/main.ae`, `arbace/tls.ae`; LICENSE.md; README.md; Makefile.
- The local repository `/root/arbace` (`git count-objects -vH`: 1,017.44 MiB in packs; 17 tags), the remote `mac`
  (`/root/arbace-mac.git`: 48 refs), `.tmp/keep/deleted-branches-1209.txt` (241 lines), the store's `_rotation` records (196
  `.runs` files, 15 distinct commits).
- `/root/kernel-demo` and `/root/ghidra-demo` (bare repositories), HEAD, by `git grep` for `github.com/arbace/arbace` and
  `/root/arbace`.
- Git's documentation for `git commit-tree`, `git clone --shared` (alternates), `git describe --match`, and GitHub's rule that a
  release's tag is a tag of the repository, as known (**to verify** against the current GitHub documentation before GG1: the
  release download URL form `releases/download/TAG/ASSET`, and the refusal of shallow pushes).

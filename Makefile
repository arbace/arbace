# A familiar entry point for newcomers: every target runs a script of bin/, which holds the
# logic and caches by content (Make tracks no dependencies; all targets are phony). Keep it in
# step with bin/: a target's line names the script and options it runs, and `make check-makefile`
# (in bin/gate) checks that every script named here exists. The environment passes through
# (ARBACE_GO_ARCHES, ARBACE_GOROOT, ...); see each script's
# header for its own.
# `make help` lists the targets from their `##` comments.

.DEFAULT_GOAL := help
SHELL := /bin/bash
CLOJURE_TESTS_GO ?= target/arbace-go/amd64/arbace-tests

.PHONY: help seed-check seed-fetch seed-published seed-publish-commands seed-mirror stage0 seed-verify reseed build build-tests build-java smoke repl fixpoint goi-table goi-table-size \
  program programs-check programs-essential gate gate-full gate-full-parallel night night-plan gate-weekly-plan gate-plan gate-steps landing-check gate-costs gate-why gate-audit gate-prune gate-prune-worktrees gate-queue corpus-dedup cover-build gate-clean gate-full-clean gate-full-clean-only gate-clean-plan gate-pins gate-full-concurrent gate-full-clean-lanes gate-lanes-plan gate-mem-check gate-subsets gate-subsets-check gate-demos java-check-judge provenance-check reap crops-score homogeneity records-check core-inventory core-kernel core-kernel-c markers-check hooks suite oracle diffcheck generated-check gate-tests verify jdk-verify jrt-derive-check edge-verify javac-verify javac-edge-verify javac-classes javac-modules javac-platform-build fixtures-verify tamago-verify java-project-test javac-gensrc javac-platform-gensrc javac-descriptors jdk26u-fetch jdk26u-check arbace-2026-fetch arbace-2026-check java-project-fetch jrt-deflate jrt-rbprops jrt-files-check go-whim-fetch go-whim-check go-whim-test \
  toolchain-verify x509roots-verify repr-go-roundtrip repr-go-roundtrip-text repr-go-native-check \
  repr-java-check repr-java-suite-jvm repr-java-roundtrip repr-java-text repr-java-jdk repr-java-parse-check repr-java-front-check repr-java-attr-check repr-java-nojavac-check repr-java-closure-check repr-java-platform-pack repr-java-platform-check repr-clojure-check repr-clojure-roundtrip repr-haskell-roundtrip repr-haskell-iface repr-haskell-text repr-haskell-layout repr-haskell-test repr-rust-roundtrip repr-rust-iface repr-rust-text repr-rust-pretty repr-rust-behaviour repr-rust-code repr-rust-all repr-rust-test repr-cpp-host-record repr-cpp-host-check repr-cpp-pins-check repr-cpp-target-gen repr-cpp-target-verify repr-cpp-target-oracle repr-cpp-record-dumps repr-cpp-verify-dumps repr-cpp-cxxdump-build repr-cpp-cxxdump-test repr-cpp-spec-check repr-cpp-c2j-check repr-scheme-c2j-check repr-ocaml-c2j-check repr-cpp-pp-check repr-cpp-ppref-build repr-cpp-ppref-fidelity repr-cpp-pp-record repr-cpp-cxxdump-check repr-cpp-roundtrip repr-cpp-roundtrip-corpus repr-cpp-pp-essential repr-cpp-roundtrip-essential repr-cpp-pp-record-results repr-llvm-roundtrip cppi-lower-check cppi-lower-corpus cppi-lower-essential cpp-essential cppi-runtime-build cppi-testsuite cppi-selftest cppi-run cppi-runtime-ci cppi-record-ref cppi-check cppi-check-aot cppi-route-compare cppi-divergences cppi-divergences-aot repr-c-host-record repr-c-host-check repr-c-ccdump repr-c-check repr-c-record repr-c-parse-check repr-c-read repr-c-print repr-c-roundtrip repr-c-corpus-dedup repr-c-record-gcc repr-c-c23 ci-diagnose ci-run ci-check ci-check-aot ci-dg ci-dg-essential ci-judge-test ci-c2j-check ci-cinterp-check ci-aot-translate ci-repl-session ci-divergences ci-musl ci-runtime ci-cirun-build ci-annot ci-annotations ci-annotations-record ci-record-ref ci-synth ci-synth-check goi-annotations goi-test goi-check goi-check-aot goi-check-aot-essential goi-check-nethttp goi-check-nethttp-arbace goi-divergences goi-divergences-aot java-check java-check-compiled java-check-analyze java-check-compiled-essential java-check-print java-check-nread java-check-diagnostics java-check-essential java-check-ref alpine-check alpine-test clean \
  java-check-oracle java-check-rejudge java-check-stale java-verdicts java-golden ci-musl-lock-test \
  rsi-samples rsi-lower-check rsi-lower-check-all rsi-lower-check-native-all rsi-std-build rsi-std-record rsi-runtime-build rsi-runtime-ci rsi-aot-lib ci-aot-lib rsi-record-ref rsi-check rsi-check-aot rsi-check-all rsi-divergences rsi-synthetic rsi-synthetic-check rsi-judge-test rsi-shim-check rsi-check-essential \
  repr-llvm-record-opt repr-llvm-record-rt llvmi-ir-make llvmi-ir-make-rt repr-llvm-records-verify llvmi-run llvmi-check llvmi-check-aot llvmi-record-ref llvmi-divergences llvmi-derived-check cppi-codegen-check cppi-codegen-gen \
  repr-llvm-check repr-llvm-check-essential repr-llvm-probes-check repr-llvm-probes-oracle repr-llvm-reviewed-check repr-llvm-judge-out-check llvm-controls-test llvmi-check-essential \
  repr-asm-extract repr-asm-pins repr-asm-ensure asm-essential asm-amd64-essential asm-arm64-essential repr-asm-lists repr-asm-read repr-asm-print repr-asm-roundtrip repr-asm-record repr-asm-roundtrip-arm64 repr-asm-record-arm64 repr-asm-roundtrip-riscv64 repr-asm-record-riscv64 repr-asm-go-riscv64 repr-asm-divergences \
  repr-asm-table repr-asm-table-check repr-asm-encode-check repr-asm-encode-record repr-asm-print-oracle \
  repr-asm-object repr-asm-object-check repr-asm-object-record repr-asm-object-oracle repr-asm-object-verdict repr-asm-object-verdict-record repr-asm-backend-check \
  repr-asm-link repr-asm-link-dump repr-asm-run-check repr-asm-run-record repr-asm-link-oracle \
  repr-asm-table-arm64 repr-asm-table-check-arm64 repr-asm-table-oracle-arm64 repr-asm-encode-check-arm64 repr-asm-encode-record-arm64 repr-asm-object-roundtrip-arm64 \
  repr-asm-decode repr-asm-decode-object repr-asm-decode-check repr-asm-decode-record \
  a64i-light a64i-run a64i-trace a64i-check a64i-record a64i-table-check a64i-go-check a64i-go-tools a64i-go-compile a64i-goroot-check a64i-arbace-check \
  a64m-light a64m-run a64m-check x86m-light x86m-run x86m-check x86i-light x86i-run x86i-decode-text x86i-trace x86i-gen x86i-gen-check x86i-synth x86i-check x86i-record x86i-decode-check x86i-decode-record \
  repr-rust-native-check \
  repr-rust-native-errors \
  rust-front-corpus rust-front-mir-check rust-front-codegen-check rust-front-coverage rust-front-collect rust-front-run-native rust-front-oracles rust-front-expand-check rust-front-resolve-check rust-front-hir-check rust-front-collect-check rust-front-typeck-check rust-front-build-check rust-front-pass-check rust-front-run-built rust-front-capture-check rust-front-essential rust-front-rsi-build rust-front-rsi-native rsi-check-front-own rust-front-records-make rust-front-records-verify \
  suite-aot suite-aot-essential suite-divergences java-forms-verify java-forms-update reap-record-native-check \
  repr-c-gcc-tests repr-scheme-fetch repr-scheme-ucd-fetch repr-scheme-ucd-check repr-scheme-check repr-scheme-check-quick repr-scheme-record repr-scheme-spec repr-scheme-roundtrip si-vendor-verify si-boot si-boot-check si-test si-test-record si-check-suite si-fixpoint si-unit si-light si-test-si si-interp-check si-check si-check-record-ref si-srfi si-srfi-record si-srfi-aot si-aot-check si-aot-check-record si-bench si-divergences si-r7rs si-r7rs-record si-r7rs-chez si-r7rs-chez-record si-r7rs-chibi si-r7rs-chibi-record si-r7rs-chibi-test si-r7rs-chibi-test-record si-chibi-tests si-chibi-tests-record si-ecraven si-ecraven-record si-ecraven-chez si-ecraven-chez-record si-ecraven-chibi si-ecraven-chibi-record si-mats si-mats-record si-corpora-files si-corpora-divergences repr-ocaml-ocdump repr-ocaml-spec-check repr-ocaml-samples repr-ocaml-corpus repr-ocaml-corpus-count repr-ocaml-roundtrip repr-ocaml-roundtrip-all repr-ocaml-check repr-ocaml-text repr-ocaml-cmi repr-ocaml-dumps oi-stdlib oi-build oi-table-check oi-check oi-divergences oi-record-ref oi-repl oi-aot-lib oi-check-aot oi-divergences-aot oi-suite-check oi-suite-check-aot oi-suite-divergences oi-suite-expect oi-suite-rollup oi-suite-record-ref repr-ocaml-opam repr-python-fetch repr-python-pins repr-python-count repr-python-spec-check repr-python-samples repr-python-roundtrip repr-python-record repr-python-check repr-python-text repr-python-text-record pyi-gen pyi-gen-check pyi-record-ref pyi-record-ref-check pyi-scope-check pyi-compile-check pyi-run pyi-repl pyi-repl-check pyi-lib-test pyi-lib-test-oracle pyi-runtime-print pyi-runtime-read pyi-runtime-vet pyi-runtime-check \
  repr-scheme repr-scheme-roundtrip-record si-essential si-aot-essential scheme-read-essential scheme-essential \
  repr-python-lex-check repr-python-lex-record repr-python-pegen repr-python-pegen-check repr-python-parse-check repr-python-parse-record repr-python-ast-check repr-python-records-record repr-python-records-verify pyi-lib-test-record pyi-runtime-tables pyi-aot pyi-aot-check pyi-aot-check-record pyi-bench pyi-bench-record pyi-check pyi-check-record pyi-records pyi-records-slice pyi-divergences pyi-cover pyi-c2j-check pyi-table-check pyi-clib-build pyi-clib-verify pyi-clib-undefined pyi-clib-exe pyi-aot-lock-test python-essential \
  oi-check-compiled check-makefile read-print-diff \
  repr-ocaml-native-check repr-ocaml-menhir repr-ocaml-ocamllex-check repr-ocaml-ocamlyacc-check oi-reap-switch \
  oi-typer-check oi-stdlib-check oi-check-native oi-typer-probe oi-repl-check-native repr-ocaml-types oi-judges-fixtures \
  oi-check-ocdump oi-own-verdicts \
  repr-haskell-native-check repr-haskell-target-probe repr-haskell-tables-check repr-haskell-rename-check repr-haskell-typecheck-check repr-haskell-lib-check repr-haskell-lib-check-record repr-haskell-lib-stg repr-haskell-lib-check-own repr-haskell-lib-stg-own repr-haskell-stg-check repr-haskell-run-check repr-haskell-run-check-nofib hsi-pins hsi-spec-check hsi-golden hsi-tests hsi-dumps hsi-generate hsi-record-ref hsi-build hsi-pgo-record hsi-stubs-build hsi-repl-session hsi-check hsi-check-core hsi-check-essential hsi-check-aot hsi-check-aot-o1 hsi-record-ref-o1 hsi-primops hsi-libm-check hsi-runtime-check repr-haskell-test-oracle repr-haskell-record-corpus hsi-record-libs hsi-record-progs oracle-records-list oracle-records-check oracle-records-verify oracle-records-record oracle-records-mirror pyi-bytecode-check pyi-golden repr-haskell-lib-check-own-base repr-haskell-lib-stg-own-base pyi-universe pyi-universe-check

help: ## list the targets
	@awk 'BEGIN {FS = ":.*## "} /^## / {printf "\n%s\n", substr($$0, 4)} \
	  /^[a-z0-9-]+:.*## / {printf "  %-22s %s\n", $$1, $$2}' $(MAKEFILE_LIST)

## The bootstrap: the seed (seed/, bin/seed)
seed-check: ## the seed's pin and places checked, the archive when it is in the cache (bin/seed --check; GG1, doc/GREAT-GREAT-SURVEY.md)
	bin/seed --check
seed-fetch: ## the seed by its pin into the main checkout's .tmp/seeds (the cache, the Mac's mirror, GitHub's release), checked (bin/seed --fetch)
	bin/seed --fetch
seed-published: ## every place of the seed holds it: the mirror's seeds branch the pinned bytes, a release URL answering (bin/seed --published)
	bin/seed --published
seed-publish-commands: ## the commands that publish the pinned seed (a GitHub release, the mirror's seeds branch), printed, none run (bin/seed --publish-commands)
	bin/seed --publish-commands
seed-mirror: ## the pinned seed committed on the mirror's orphan branch seeds and pushed to the Mac's repository (bin/seed --mirror --push)
	bin/seed --mirror --push
stage0: ## stage 0 built from the seed by Go's toolchain alone (bin/seed --build)
	bin/seed --build
seed-verify: ## the seed printed again from its commit; stage 0 = G1 = G2 = G3 (bin/seed --verify)
	bin/seed --verify
reseed: ## the fixpoint, then the seed packed from its G3 into the cache and pinned; prints its publishing (rare; commit the pin)
	bin/arbace-go --fixpoint
	ARBACE_SEED_GO_BUILD=target/arbace-go/fixpoint/g3 bin/seed --make

## Arbace: the Go build (bin/arbace-go)
build: ## the executables, amd64 and arm64 (bin/arbace-go --build)
	bin/arbace-go --build
build-tests: ## the test build with the suite's Java fixtures (bin/arbace-go --build-tests)
	bin/arbace-go --build-tests
build-java: ## javac's tool build: the program with javac's forms, jdk/javac (bin/arbace-go --build-java)
	bin/arbace-go --build-java
smoke: ## the smoke test (bin/arbace-go --smoke)
	bin/arbace-go --smoke
repl: ## Arbace's REPL (bin/arbace-go, built first when needed)
	bin/arbace-go
fixpoint: ## G1 by stage 0, G2 by G1, G3 by G2; G2 = G3 required (bin/arbace-go --fixpoint)
	bin/arbace-go --fixpoint
program: ## a user's program of DIR=...: its namespaces (.ae, and .clj, .cljc translated by repr/clojure), Java forms and Go forms (compiled through its own goi table) built into one executable (bin/arbace-go --build-program DIR)
	bin/arbace-go --build-program $(DIR)
program-mutant: ## a kept program's mutant (doc/go/BUILD.md, "A mutant"): DIR=...'s forms kept by ARBACE_PROGRAM_KEEP=1 built again with one function rewritten by the record MUTANT=..., no j2g run (bin/arbace-go --build-program DIR --mutant MUTANT)
	bin/arbace-go --build-program $(DIR) --mutant $(MUTANT)
build-go-mutant-test: ## the mutant's unit tests (no Go build), then test/build/go/hello and its mutants built and run: the original passes, each mutant fails a run (bin/build-go mutant-test --build)
	bin/build-go mutant-test --build
build-go-print-cache-test: ## the print cache's digests: a damaged entry or index is said and made again (no Go build; bin/build-go print-cache-test)
	bin/build-go print-cache-test
programs-check: ## the samples of test/programs (Clojure, Java forms, Go forms, mixed) built and run against their runs, as bin/gate --full (bin/arbace-go --build-program --check)
	bin/arbace-go --build-program --check
java-project-test: ## the Java project model's fixtures: test/programs/java-project's modules compiled by javac on Arbace and read by repr/java from both trees and without javac, its closure and multi-release reports, the controls (bin/java-project test; after `make build-java`)
	bin/java-project test

jdk26u-fetch: ## jdk26u's tree at the pinned commit fetched shallow into the main checkout's .tmp/jdk26u and checked by its commit and tree id (bin/jdk26u fetch; JO1, doc/JDK-OPTIONAL-SURVEY.md)
	bin/jdk26u fetch

jdk26u-check: ## the tree the tools read (/root/jdk26u at the pin, else the fetched one) held to the pin's commit and tree id (bin/jdk26u check)
	bin/jdk26u check

arbace-2026-fetch: ## arbace-2026's pinned commits (the frozen tags, the seed's commit) fetched shallow into the main checkout's .tmp/arbace-2026.git, checked by their tree ids (bin/arbace-2026 fetch; GG2, doc/GREAT-GREAT-SURVEY.md)
	bin/arbace-2026 fetch

arbace-2026-check: ## arbace-2026's store held to the pins' commits and tree ids (bin/arbace-2026 check)
	bin/arbace-2026 check

go-whim-fetch: ## go-whim's tree at the pinned commit fetched shallow into the main checkout's .tmp/go-whim and checked by its commit and tree ids (bin/go-whim fetch)
	bin/go-whim fetch

go-whim-check: ## the tree the C, Scheme and OCaml readers read (GOWHIM, ../go-whim at the pin, else the fetched one) held to the pin's commit and every tree id (bin/go-whim check)
	bin/go-whim check

go-whim-test: ## bin/go-whim's fake-repository test: refusals at a wrong commit, tree id and changed file, the resolver's order, no network (bin/go-whim test)
	bin/go-whim test

java-project-fetch: ## the pinned Maven artifacts of Arbace's own Java fixtures (JUnit, hamcrest-core) into the main checkout's .tmp/maven, checked by size and SHA-256 (bin/java-project fetch; FROM=DIR copies from a local repository)
	bin/java-project fetch $(if $(FROM),--from $(FROM),)

bytecode-check: ## classes defined from class-file bytes: test/bytecode's programs run, its verifier cases and 900 mutants judged by arbace.lang.Bytecode, the programs against the JDK's results, the mutants against the JVMS's stated verdicts (test/jvm/bytecode-jvms-verdicts.edn; HotSpot's beside), with the negative control (bin/bytecode-check [EXE]; seconds; doc/classes/BYTECODE-SURVEY.md)
	bin/bytecode-check $(EXE)

bytecode-record: ## rewrites test/bytecode/expected.edn: the programs on jdk26u's java and HotSpot's verdicts of the mutants (bin/bytecode-check --record-jdk [EXE])
	bin/bytecode-check --record-jdk $(EXE)

repr-jvm-unit: ## repr/jvm's own tests: JVM forms by hand decoded again, read back, and the fallbacks to bytes; symbolic forms by hand assembled with javac's choices and with stated ones (bin/repr-jvm unit; seconds; doc/jvm/SPEC.md)
	bin/repr-jvm unit

repr-jvm-corpus-list: ## the JVM .class crop's corpora (test/jvm/corpora.edn), each with its count recorded and on this host and its pin's state (bin/repr-jvm corpus list)
	bin/repr-jvm corpus list

repr-jvm-corpus-check: ## each JVM .class corpus against its pin or digest: the own platform's 68 module hashes, the javac corpora's digests, the frozen jar's SHA-256 (bin/repr-jvm corpus check)
	bin/repr-jvm corpus check

repr-jvm-corpus-make: ## the corpora repr/jvm makes: bytecode-check's 24 class files from committed sources into test/bytecode/classes (JVS12), test/java/jls's programs by javac on Arbace (bin/repr-jvm corpus make bytecode-check, java-jls)
	bin/repr-jvm corpus make bytecode-check
	bin/repr-jvm corpus make java-jls

repr-jvm-roundtrip: ## every class file of the JVM .class corpora on this host read into its :full forms, printed back byte for byte and its .ae text read back, against test/jvm/roundtrip-results.edn, with the negative controls (bin/repr-jvm roundtrip; about 5 minutes at 6 processes)
	bin/repr-jvm roundtrip $(if $(JOBS),--jobs $(JOBS),)

repr-jvm-record: ## the round trip recorded into test/jvm/roundtrip-results.edn (bin/repr-jvm roundtrip --record)
	bin/repr-jvm roundtrip --record $(if $(JOBS),--jobs $(JOBS),)

repr-jvm-symbolic: ## the symbolic layer (JV2): every class file read into symbolic forms, assembled back byte for byte with its choices and the same class without them (javac's emulated), byte identity counted, against test/jvm/symbolic-results.edn, with the negative controls (bin/repr-jvm symbolic; about 17 minutes at 6 processes)
	bin/repr-jvm symbolic $(if $(JOBS),--jobs $(JOBS),)

repr-jvm-classfile-check: ## repr/jvm's read against java.lang.classfile's model on the tools' host, an N-version check over every corpus, against test/jvm/classfile-results.edn, with its controls (bin/repr-jvm classfile-check)
	bin/repr-jvm classfile-check $(if $(JOBS),--jobs $(JOBS),)

repr-jvm-checks: ## the JVM .class format checks (JVMS 4.8, HotSpot's texts): the JVMS-stated mutants by their stated verdicts, bytecode-check's 900 by the JVMS's stated verdicts (JVS13 (a)), the controls, against test/jvm/checks-results.edn (bin/repr-jvm checks; about a minute)
	bin/repr-jvm checks

repr-jvm-checks-corpora: ## every class file of the JVM .class corpora on this host through the format checks, each well-formed, against test/jvm/checks-corpora.edn (bin/repr-jvm checks --corpora)
	bin/repr-jvm checks --corpora $(if $(JOBS),--jobs $(JOBS),)

javad-convert: ## alliin's decompiler (jvm/alliin/alliin-decompiler-6b82f937.tar.xz) read by repr/java into jvm/alliin/java/ with its provenance jvm/alliin/forms.edn (bin/javad vendor convert; JV5; a corpus read: under bin/heavy-lock)
	bin/javad vendor convert

javad-verify: ## jvm/alliin/java/ read afresh and compared byte for byte, the provenance but its host (bin/javad vendor verify)
	bin/javad vendor verify

javad-build: ## alliin's decompiler built as an Arbace program, target/arbace-go/programs/javad (bin/javad build: bin/arbace-go --build-program jvm/alliin under bin/heavy-lock)
	bin/javad build

javad-check: ## JV5's exit against test/jvm/alliin/oracle-jv5.edn: P1's classes decompiled by javad on Arbace byte for byte as on the JVM, and the self-decompilation fixpoint with javac on Arbace (bin/javad check)
	bin/javad check

repr-jvm-checks-oracle: ## by hand, the oracle tier's: the own mutants on jdk26u's JDK, HotSpot's verdicts and messages against the stated ones and the checker's (bin/repr-jvm checks-oracle; never a check)
	bin/repr-jvm checks-oracle

jvmi-make: ## the JVM .class crop's java corpus: java-check's run tests compiled by javac on Arbace into .tmp/jvmi/corpora/java, kept by key (bin/jvmi make java; minutes)
	bin/jvmi make java $(if $(JOBS),--jobs $(JOBS),)

jvmi-check: ## the JVM .class crop's eval: class files run by the executable's loader over bytecode-check's cases, the JVMS-stated format mutants, java-check's class files and the frozen jar, each judged by its own verdict against test/jvm/check-eval.edn (bin/jvmi check; doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: JV4")
	bin/jvmi check $(if $(JOBS),--jobs $(JOBS),)

jvmi-three-ways: ## the JVM .class crop's differential: each java test's verdict from its class files against its Java forms' (Java's interp level) and its decompiled Java's (bin/jvmi three-ways)
	bin/jvmi three-ways

jvmi-subsets: ## the JVM .class crop's nightly subsets of the java corpus by the gate's rule, test/jvm/subsets.edn (bin/jvmi subsets; CHECK=1 compares; JVS26 (a))
	bin/jvmi subsets $(if $(CHECK),--check,)

jvmi-night-whole: ## the JVM .class crop's whole java corpus, once, on JVMI_EXE under the heavy lock (6 jobs, HEAVY_MEM_GIB 18, about 15 h; RECORD=1 records it; bin/jvmi night whole; JVS26 (a))
	bin/jvmi night whole $(if $(RECORD),--record,)

jvmi-night: ## the JVM .class crop's nightly rotation: the subset and a seventh of the java corpus under the heavy lock (bin/jvmi night rotate [K]; K=0..6, default the day's)
	bin/jvmi night rotate $(K)

.PHONY: jvmi-aot jvmi-aot-route jvmi-aot-b2j
jvmi-aot-b2j: ## JV8's heavy part, b2j's AOT route: each java case's and jls program's classes lifted by b2j, translated by j2g in shards of programs, built and run against the eval verdicts, test/jvm/check-aot-b2j.edn (bin/jvmi aot-b2j; LIST=FILE; RECORD=1 records; heavy: under bin/heavy-lock)
	bin/jvmi aot-b2j $(if $(LIST),--list $(LIST),) $(if $(RECORD),--record,)

jvmi-aot: ## JV7, the decompiler route's AOT: each java case decompiled by javad, recompiled to the same code, read by repr/java, translated by j2g in shards of programs, built and run against the eval verdicts, test/jvm/check-aot.edn (bin/jvmi aot; ONLY=LIST; RECORD=1 records; heavy: under bin/heavy-lock)
	bin/jvmi aot $(if $(ONLY),--only $(ONLY),) $(if $(RECORD),--record,)

jvmi-aot-route: ## the decompiler route's light steps alone, to each case's Java forms and program directory (bin/jvmi aot --route-only; ONLY=LIST; minutes)
	bin/jvmi aot --route-only $(if $(ONLY),--only $(ONLY),)

.PHONY: javad-source javad-source-essential javad-source-repros
javad-source: ## JV6, the source level: alliin's nine modules decompiled by javad on Arbace, compiled again by javac on Arbace with the build's options, judged per class (same code, same class, byte for byte the -g:vars variant's) against test/jvm/source-results.edn with the negative controls (bin/javad source run; REPR_JAVA_EXE; heavy)
	bin/javad source run nine

javad-source-essential: ## the source level over test/jvm/source-essential.txt's classes (bin/javad source run --only; minutes)
	bin/javad source run --only test/jvm/source-essential.txt

javad-source-repros: ## the source level's repros of the decompiler's classes, test/jvm/source-repros/ (each with its control): decompiled text byte for byte expected/'s and same code (bin/javad source repros; seconds)
	bin/javad source repros

.PHONY: jvm-essential jvmi-essential
jvm-essential: ## JV9: the JVM .class crop's essential step as the gate runs it (test/gate/steps.edn's jvm-essential, the crops tier): repr/jvm's unit tests, the pack, the frozen jar's and the pack's round trip, symbolic layer and format checks, with their controls
	bin/repr-jvm unit && test/jvm/absent-corpus-test.bash && test/jvm/frozen-jar-fetch-test.bash && test/jvm/three-ways-control-test.bash && bin/repr-jvm pack check && bin/repr-jvm corpus check frozen-jar && env REPR_JVM_FROM_PACK=1 bin/repr-jvm roundtrip --jobs 2 frozen-jar bytecode-check javac-samples-java javac-samples-module java-jls && env REPR_JVM_FROM_PACK=1 bin/repr-jvm symbolic --jobs 2 bytecode-check javac-samples-java javac-samples-module java-jls && env REPR_JVM_FROM_PACK=1 bin/repr-jvm checks && env REPR_JVM_FROM_PACK=1 bin/repr-jvm checks --corpora --jobs 2 bytecode-check javac-samples-java javac-samples-module java-jls && env REPR_JVM_FROM_PACK=1 bin/repr-jvm jvms derive && env REPR_JVM_FROM_PACK=1 bin/repr-jvm jvms control

jvmi-essential: ## JV9: the crop's second essential step, the loader's bytecode corpus on JVMI_EXE (the gate's executable) against test/jvm/check-eval.edn, with the eval family's controls (bin/jvmi check --corpus bytecode)
	env ARBACE_MEM_GIB=3 bin/jvmi check --corpus bytecode --jobs 1

jrt-files-check: ## go/arbace/jrt.ae's file lists against go/arbace/jrt's files, with its negative control (bin/jrt files-check --control; seconds)
	bin/jrt files-check --control
jrt-deflate: ## jrt's Deflater against the JDK's recorded bytes, 171 pairs, with its negative control (bin/jrt deflate [EXE]; seconds)
	bin/jrt deflate $(EXE)

jrt-manifest: ## jrt's manifest, its test file and member tables from java.base's class files and the recorded order, no JVM (bin/jrt manifest --api; seconds)
	bin/jrt manifest --api

jrt-rbprops: ## jrt's ResourceBundle.getBundle with .properties bundles, 8 cases against the JDK's answers, with its negative controls (bin/jrt rbprops [EXE] [--copy]; seconds)
	bin/jrt rbprops $(EXE) $(COPY)

programs-essential: ## the mixed sample and the one that must not build, as bin/gate runs them (bin/arbace-go --build-program --check mixed bad-go)
	bin/arbace-go --build-program --check mixed bad-go
goi-table: ## goi's table of compiled packages and its digests (bin/goi table; the build runs it)
	bin/goi table
goi-table-size: ## the table's size in the executable, the invokers' part (bin/goi table --size; after `make build`)
	bin/goi table --size

## Checks
gate: ## the essential gate, for every change to main; a check that passed at its key is skipped (bin/gate)
	bin/gate
gate-full: ## the full gate, one step after another, at milestones (bin/gate --full)
	bin/gate --full
gate-full-parallel: ## the full gate's chains concurrently (GATE_FULL_PARALLEL=1 bin/gate --full)
	GATE_FULL_PARALLEL=1 bin/gate --full
night: ## the night's gate on this checkout: bin/gate --nightly, on the night that starts on Saturday bin/gate --weekly (GDS1 (a), GD1; bin/night; TIER=nightly|weekly)
	bin/night $(if $(TIER),--tier $(TIER)) $(if $(CONCURRENT),--concurrent)
night-plan: ## the night's tier and its plan (bin/night --plan; TIER=nightly|weekly)
	bin/night --plan $(if $(TIER),--tier $(TIER))
gate-weekly-plan: ## the weekly tier's plan: --full with every part, the :clean-only weekly parts too (bin/gate --weekly --plan)
	bin/gate --weekly --plan
gate-plan: ## the full gate's plan: each step run, skipped, built or not needed, and why (bin/gate --full --plan)
	bin/gate --full --plan
gate-steps: ## the steps STEPS=NAME,... alone, with what they need, each pass recorded for a later gate to skip (bin/gate --steps; PLAN=--plan: the decisions)
	env -u STEPS -u PLAN bin/gate --steps "$(STEPS)" $(PLAN)
landing-check: ## a landing's short checks: the steps changed since BASE that need no build and take under two minutes (bin/landing-check; BASE=origin/main, DRY=1: the choice alone)
	bin/landing-check $(if $(DRY),--dry) $(BASE)
gate-costs: ## each step's cost from the store of passes (the last 5: wall, CPU, peak), per crop and tier against steps.edn's :budgets (bin/gate --full --costs)
	bin/gate --full --costs
gate-why: ## why STEP=... runs: its key's inputs, its passes, what changed since the latest (bin/gate --why STEP)
	bin/gate --why $(STEP)
.PHONY: filecheck filecheck-oracle filecheck-oracle-record
filecheck: ## FileCheck's command line on arbace.filecheck, Arbace's port of LLVM's FileCheck (doc/mlir/FILECHECK.md; ARGS=..., INPUT=file; bin/filecheck)
	bin/filecheck $(ARGS) < $(or $(INPUT),/dev/null)
filecheck-oracle: ## by hand: arbace.filecheck against the host's FileCheck on the oracle pairs, byte for byte, against test/mlir/filecheck-oracle.edn and the negative controls (bin/filecheck oracle)
	bin/filecheck oracle
filecheck-oracle-record: ## the oracle pairs' agreement recorded into test/mlir/filecheck-oracle.edn (bin/filecheck oracle --record)
	bin/filecheck oracle --record
.PHONY: filecheck-self-check filecheck-self-check-host filecheck-self-check-record
filecheck-self-check: ## llvm/test/FileCheck's tests by their lit verdicts through arbace.mlir.lit over arbace.filecheck, against lit's own, the classes and the negative controls (doc/mlir/LIT.md; bin/filecheck self-check)
	bin/filecheck self-check
filecheck-self-check-host: ## the same with the host's FileCheck in arbace.filecheck's place, a development mode proving the lit layer alone, never recorded (bin/filecheck self-check --filecheck host)
	bin/filecheck self-check --filecheck host
filecheck-self-check-record: ## the self-check's rows recorded into test/mlir/filecheck-results.edn (bin/filecheck self-check --record)
	bin/filecheck self-check --record
.PHONY: filecheck-bench filecheck-bench-record
filecheck-bench: ## arbace.filecheck's speed: workloads made from MLIR's tests timed in one process, their outputs' digests against test/mlir/filecheck-bench.edn with the negative controls of test/mlir/controls-filecheck-bench.edn (doc/mlir/FILECHECK.md, "Speed: as built"; bin/filecheck bench)
	bin/filecheck bench
filecheck-bench-record: ## the bench's output digests recorded into test/mlir/filecheck-bench.edn (bin/filecheck bench --record)
	bin/filecheck bench --record
gate-audit: ## audit STEP=... (every check without): the files a step reads under strace against its declared inputs in test/gate/steps.edn; an undeclared read fails (bin/gate --audit)
	bin/gate --audit $(STEP)
gate-prune: ## the gate's store, executables and every cache of test/gate/caches.edn by its rule (GD4): the last 5 passes and 30 days per step, the newest 3 executables, Go's cache to 8 GiB, ... (bin/gate --prune; DRY=--dry-run, CHEAP=--cheap)
	bin/gate --prune $(DRY) $(CHEAP)
gate-prune-worktrees: ## the worktrees merged into mac/next and idle for a day, listed, never removed (bin/gate --prune --dry-run --worktrees)
	bin/gate --prune --dry-run --worktrees
gate-clean: ## the essential gate clean: a fresh clone of HEAD's commit, empty caches, stage 0 and the executables built fresh, every step audited, its record test/gate/clean-TAG.edn (bin/gate --clean; TAG=...)
	bin/gate --clean $(if $(TAG),--tag $(TAG))
gate-full-clean: ## the clean run at a tag: bin/gate --full --clean (all parts, every step audited, Java's levels on the read's cache forced; hours; TAG=...)
	bin/gate --full --clean $(if $(TAG),--tag $(TAG))
gate-full-clean-only: ## the clean run's rerun of some steps, merged into its record: bin/gate --full --clean --only ONLY (default failed,changed; TAG=...)
	bin/gate --full --clean --only "$${ONLY:-failed,changed}" $(if $(TAG),--tag $(TAG))
gate-clean-plan: ## the clean --full run's plan: every step, every part, an empty store (bin/gate --full --clean --plan)
	bin/gate --full --clean --plan
gate-pins: ## what a clean run takes from outside its clone, checked by its pins: TamaGo's go, jdk26u and its platform, the system JDK, the frozen jar (bin/gate --pins)
	bin/gate --pins
gate-full-concurrent: ## the full gate's chains at once, the big lock held once for the run, each step admitted by its declared memory in two lanes (GTS227 (a); bin/gate --full --concurrent)
	bin/gate --full --concurrent
gate-full-clean-lanes: ## the clean run at a tag in the memory lanes: the chains at once, the big steps one at a time, the rest beside (GTS227 (a); bin/gate --full --clean --concurrent; TAG=...)
	bin/gate --full --clean --concurrent $(if $(TAG),--tag $(TAG))
gate-lanes-plan: ## the clean run's plan in the lanes, each step's lane and a simulated schedule (bin/gate --full --clean --concurrent --plan)
	bin/gate --full --clean --concurrent --plan
gate-mem-check: ## every step's declared :mem-gib against the peaks recorded in the store and the clean records (bin/gate --full --mem-check)
	bin/gate --full --mem-check
gate-subsets: ## GD2: the nightly rotation's subsets made by the stated rule from the records (bin/gate-subsets [ARGS="java|c|go|cpp"]; test/gate/subsets.ae; no runs)
	bin/gate-subsets $(ARGS)
gate-subsets-check: ## GD2: the committed subsets against the rule's, exit 1 on a difference (bin/gate-subsets --check)
	bin/gate-subsets --check
gate-demos: ## GTS42 (a): a classes file and a j2g comment changed in a scratch worktree, the full plan of each (after the builds it needs), reverted (bin/gate-demos; RECORD=test/gate/clean-TAG.edn)
	bin/gate-demos $(if $(RECORD),--record $(RECORD))
gate-queue: ## the host's big-job lock's queue: the tickets of bin/heavy-lock, oldest first, each with its slot (1 or 2) or waiting (FIFO in front of two memory-gated slots, GT5, 2026-11-23; bin/heavy-lock --queue)
	bin/heavy-lock --queue
cover-build: ## GT8.3: the cover build, the gate's executable and test build with Go's coverage of the crops' code under check, kept in ARBACE_GATE_EXES/cover-KEY20 (bin/cover build; heavy: run under the host's lock)
	bin/cover build
provenance-check: ## the provenance files' repr/java hash equals the reader's (bin/provenance-check; the gate's essential step, seconds)
	bin/provenance-check
oracle-records-list: ## the oracles' records and packs and their state here (bin/oracle-records list; doc/ORACLE-RECORDS-SURVEY.md)
	bin/oracle-records list
oracle-records-check: ## every pinned pack in the store, its members as its manifest says, and the tampered-pack control (bin/oracle-records check)
	bin/oracle-records check
oracle-records-verify: ## a crop's records against its live toolchain, CROP=c [KIND=...] [CORPUS=...] [SAMPLE=N] (bin/oracle-records verify; a moved toolchain reported, not failed)
	bin/oracle-records verify $(CROP) $(KIND) $(if $(CORPUS),--corpus $(CORPUS)) $(if $(SAMPLE),--sample $(SAMPLE))
oracle-records-record: ## a crop's kind recorded by hand on the host with its toolchain, CROP=c KIND=... [CORPUS=...] (bin/oracle-records record)
	bin/oracle-records record $(CROP) $(KIND) $(if $(CORPUS),--corpus $(CORPUS))
oracle-records-mirror: ## the packs' mirror commands, the orphan branch oracle-packs for the Mac's bare repository (bin/oracle-records mirror; PUSH=1 pushes)
	bin/oracle-records mirror $(if $(PUSH),--push)
reap: ## the REAP matrix: read, eval, AOT, print for Clojure, Java, Go, C, C++, Scheme, OCaml, Python, LLVM IR, Rust, Haskell from the checks' recorded results; every non-pass in a class, by design or deferred (bin/reap; no runs, seconds)
	bin/reap
records-check: ## the records against their known files, judge-only: a :known row no known file lists, a stale entry, an unclassed row (bin/records-check; GD4, seconds)
	bin/records-check
.PHONY: narrowspill narrowspill-selftest
narrowspill: ## gc's narrow spills read back wide in the executable EXE=..., by function, failing on shapes shuffle and split (bin/narrowspill; stage 0 in 60 s)
	bin/narrowspill $(EXE)
narrowspill-selftest: ## narrowspill's fixtures built for amd64 and arm64, optimized and not, each scan's functions checked (bin/narrowspill selftest; 30 s)
	bin/narrowspill selftest
.PHONY: fmascan fmascan-stage0 fmascan-selftest
fmascan: ## the fused multiply-adds of EXE=... by package, function and line, failing on one in Arbace's own Go not an explicit FMA call (queue 675, slice 7; bin/fmascan; seconds)
	bin/fmascan $(EXE)
fmascan-stage0: ## the same over stage 0, with the sites the seed fuses before 675's slices (bin/fmascan stage0, test/fma/known-stage0.edn)
	bin/fmascan stage0
fmascan-selftest: ## fmascan's fixture built fused and unfused, for arm64 and amd64 at GOAMD64=v1 and v3, each verdict checked (bin/fmascan selftest; 20 s)
	bin/fmascan selftest
markers-check: ## no git conflict marker ("<<<<<<< " or ">>>>>>> " at a line's start) in a tracked file, with its negative control (bin/markers-check; seconds)
	bin/markers-check
core-inventory: ## the core's semantic inventory: every crop's heads classified once against its own sources, and the controls (bin/core-inventory; CR0, seconds)
	bin/core-inventory

core-kernel: ## the core's kernel: its samples and controls, MLIR's read corpora as units and back byte for byte, the two families, the flat dialect's sample (bin/core-kernel all; CR1, CR2, about 2 min)
	bin/core-kernel all

core-kernel-c: ## the flat dialect's proof: C's run corpora's node programs raised into core units and lowered back byte for byte (bin/core-kernel c [ARGS="--record|--only LIST"]; CR2, hours)
	bin/core-kernel c $(ARGS)

hooks: ## the opt-in pre-commit hook: bin/records-check when a commit touches a known, results or divergences file (bin/records-check --install-hook; the user's choice)
	bin/records-check --install-hook
crops-score: ## each crop's completeness, maturity and independence as percentages, from the recorded results (bin/crops-score [ARGS="--newest|--ref REF|--crop C|--tsv"]; doc/CROPS-SCORE.md; no runs, seconds)
	bin/crops-score $(ARGS)
homogeneity: ## how much of a commit is held in Arbace's forms, in percent: source, commands, checks, machine code (bin/homogeneity [ARGS="--ref REF|--record|--check|--repo DIR --classes FILE|--elf own=FILE --elf go=FILE"]; test/homogeneity/classes.edn; seconds, no gate step)
	bin/homogeneity $(ARGS)
read-print-diff: ## read-print-diff-1224's sample: each crop's reader and printer asked the same programs, each with its variants (white space, comments, line ends), the one-digit control and the probes, against test/read-print-diff/known.tsv (bin/read-print-diff [ARGS="LANG..."]; minutes)
	bin/read-print-diff $(ARGS)
reap-record-native-check: ## Go's read level's numbers, test/repr/go/native-check-results.edn, from bin/repr-go native-check's report (bin/reap record-native-check [REPORT=...])
	bin/reap record-native-check $(REPORT)
suite: ## Clojure's suite on the test build (bin/clojure-tests, CLOJURE_TESTS_GO)
	CLOJURE_TESTS_GO=$(CLOJURE_TESTS_GO) bin/clojure-tests
suite-aot: ## Clojure's suite compiled by c2j into its own program, against its reference and the eval level's (bin/clojure-tests --aot; heavy: j2g's whole-program run)
	bin/clojure-tests --aot
suite-aot-essential: ## its essential subset, as bin/gate runs it: test/clojure/essential-aot.txt's namespaces compiled alone into their own program (bin/clojure-tests --aot --essential -j 8)
	bin/clojure-tests --aot --essential -j 8
suite-divergences: ## the suite's results judged per test against the Clojure classes (bin/clojure-tests --divergences [RESULTS=...])
	bin/clojure-tests --divergences $(RESULTS)
oracle: ## the executable against the frozen JVM's results (bin/oracle check)
	bin/oracle check 'target/arbace-go/amd64/arbace -' --timeout 900 \
	  --expected test/oracle/known-go-amd64-frozen.edn

diffcheck: ## each language's two halves on the same forms: evaluated against compiled, interpreted against j2g (bin/diffcheck)
	bin/diffcheck
generated-check: ## the generated files as their generators write them: arbace/lang/go's variants (CompilerNodes.ae, CompilerAOTFn.ae) and repr/go's Go forms in go/arbace/repr/go (the dumper, gc's syntax renamed) and goi's node factories (go/arbace/goi/ops.ae, registry.ae) and jrt's module table (bin/generated-check; --update rewrites them)
	bin/generated-check

corpus-dedup: ## the corpora's duplicates (GT8): every corpus a gate step reads, byte-identical and normalized by each language's reader, per corpus, across corpora and per check, the first copy kept (bin/corpus-dedup --normalize; CROP=c,go,java,clojure)
	bin/corpus-dedup --normalize $(if $(CROP),--crop $(CROP))
gate-tests: ## the gate's own scripts' tests, test/gate/*-test.bash (bin/gate-tests; the full tier's step gate-tests since GD1)
	bin/gate-tests

## Vendored trees and recorded data, converted or recorded afresh and compared byte for byte
VERIFY := jdk-verify jrt-derive-check edge-verify javac-verify javac-classes repr-java-check repr-java-parse-check repr-java-front-check repr-java-attr-check repr-java-nojavac-check fixtures-verify java-forms-verify tamago-verify toolchain-verify \
  x509roots-verify repr-go-roundtrip repr-go-roundtrip-text repr-java-roundtrip repr-java-text \
  repr-clojure-roundtrip
verify: $(VERIFY) ## all of the below, one after another
jdk-verify: ## jdk/'s forms by repr/java and the JDK build's generators, on javac's tool executable; the edge step on the tools' host (bin/jrt-convert verify)
	bin/jrt-convert verify
jrt-derive-check: ## jrt's derived overlays made again from jdk26u and compared byte for byte (bin/jrt-convert derive --check; JCS166 (a))
	bin/jrt-convert derive --check
edge-verify: ## j2g's edge, the own record of the gate build's questions from the platform's class files (bin/j2g-edge verify; --jvm the frozen JVM's)
	bin/j2g-edge verify
j2g-unit: ## j2g's unit tests, each over a small fixture of test/j2g/unit/ with the edge and no JDK forms: seconds (bin/j2g-unit)
	bin/j2g-unit
javac-verify: ## jdk/javac, javac's forms (and the JDK build's tools, java.xml's SAX parser) read by javac on Arbace (the fixpoint), all of jdk.compiler's generated sources generated on the tool by the build's langtools tools (FlagsEnum through javac on Arbace's javax.tools API), its edge the own record of the tool build's questions; j2g translates javac's world (bin/javac-vendor verify, check)
	bin/javac-vendor verify
	bin/javac-vendor check
javac-edge-verify: ## javac's edge alone, the own record of javac's tool build's questions with its negative control (bin/javac-vendor edge-verify; --jvm the frozen JVM's, the oracle tier's javac-edge-jvm)
	bin/javac-vendor edge-verify
javac-classes: ## javac on Arbace (the tool build) compiles the baseline, samples and jdk corpora as the JVM's javac, byte for byte (bin/javac-vendor classes)
	bin/javac-vendor classes
javac-modules: ## JCS359 stage 1: every module (JAVAC_VENDOR_MODULES some) by javac on Arbace against the build's class files, options from jdk/javac/platform-build.edn, differences judged against jdk/javac/platform-own-known.edn; heavy, a night's (bin/javac-vendor classes modules --jobs 3)
	bin/javac-vendor classes modules --jobs 3
javac-platform-build: ## JCS362 (a): jdk/javac/platform-build.edn re-derived from the JDK build tree and compared (the oracle tier's check; bin/javac-vendor platform-build --check)
	bin/javac-vendor platform-build --check
javac-gensrc: ## JCS359 stage 2: the 16 modules' generated sources by the JDK build's own tools on javac's tool (the recorded runs of jdk/javac/platform-gensrc.edn, make's other rules ported), against the build's support/gensrc and jdk/javac/platform-gensrc-known.edn; light, about 2 minutes (bin/javac-vendor gensrc)
	bin/javac-vendor gensrc
javac-platform-gensrc: ## JCS362 (a), JCS359 stage 2: jdk/javac/platform-gensrc.edn re-derived from the JDK build tree and compared (the oracle tier's check; bin/javac-vendor platform-gensrc --check)
	bin/javac-vendor platform-gensrc --check
javac-descriptors: ## JCS359 stage 3: the 68 module descriptors extended as AddPackagesAttribute and jmod create extend them, against the image's and jdk/javac/platform-descriptors-known.edn; seconds (bin/javac-vendor descriptors)
	bin/javac-vendor descriptors
repr-java-check: ## repr/java's converter checks on javac's tool executable: the baseline, the samples, the module sample, the JVM suite record on these forms (bin/repr-java check)
	bin/repr-java check
repr-java-suite-jvm: ## the oracle tier's repr-java-suite-jvm: the converted baseline compiled by the frozen jar, Clojure's suite on the JVM, on a pass the record test/repr/java/suite-jvm.edn (bin/repr-java check --suite)
	bin/repr-java check --suite
repr-java-jdk: ## jdk26u's 68 modules read by repr/java on javac's tool executable, no failures, the forms as test/repr/java/expected/jdk26u.sha256; long, not in verify (bin/repr-java check --jdk)
	bin/repr-java check --jdk
repr-java-parse-check: ## repr/java's native parser: every file of the samples, the baseline, jdk/forms' and javac's sources, jdk26u's 68 modules, mutants and jdk26u's tests parsed to javac on Arbace's trees, positions included (bin/repr-java parse-check)
	bin/repr-java parse-check
repr-java-front-check: ## repr/java's converter on the native parser's trees, javac's attribution by position: its forms equal to javac's trees' over the samples, the baseline, the jdk corpus and javac's sources, and the split measured (bin/repr-java front-check)
	bin/repr-java front-check
repr-java-attr-check: ## repr/java's native attribution provider: the scope and declarations tiers answered without javac (the platform's class files read natively), each fact equal to javac on Arbace's, the forms still javac's trees', over the samples, the baseline, the jdk corpus and javac's sources (bin/repr-java attr-check)
	bin/repr-java attr-check
repr-java-nojavac-check: ## repr/java's read without javac: every corpus read by the native parser and the native provider alone (a file that meets what only javac answers read again with javac, counted), its forms equal to javac's, file for file, with its fallbacks, time and memory (bin/repr-java nojavac-check)
	bin/repr-java nojavac-check
repr-java-closure-check: ## repr/java's read closure names no javac class, as a ratchet (test/repr/java/closure-known.edn), its clean namespaces loaded in one process; light, no javac (bin/repr-java closure-check)
	bin/repr-java closure-check
repr-java-platform-pack: ## the java.base pack for the shipped reader, jdk/platform/java.base.decls and its provenance, deterministic (JN10 part 2, JFS135 (a); bin/repr-java platform-pack)
	bin/repr-java platform-pack
repr-java-platform-check: ## the pack's proof: (parse (strip b)) = (parse b) over java.base, the pack a fresh one's, its hash the provenance's (bin/repr-java platform-check)
	bin/repr-java platform-check
fixtures-verify: ## the suite's Java fixtures, on javac's tool executable (bin/clojure-tests --java-fixtures verify)
	bin/clojure-tests --java-fixtures verify
tamago-verify: ## tamago/goroot; entangled with the box, deferred: its goos and the guest's check name parts that left with the box (bin/tamago-vendor verify, check)
	bin/tamago-vendor verify
	bin/tamago-vendor check
toolchain-verify: ## tamago/cmd, Go's toolchain; the tools from it (bin/toolchain-vendor verify, check)
	bin/toolchain-vendor verify
	bin/toolchain-vendor check
x509roots-verify: ## x509roots/, Mozilla's roots (bin/x509roots-vendor verify, check)
	bin/x509roots-vendor verify
	bin/x509roots-vendor check
repr-go-roundtrip: ## Go -> forms -> Go over std, GOROOT/test and its directory tests (bin/repr-go roundtrip [--dirs])
	bin/repr-go roundtrip amd64
	bin/repr-go roundtrip linux/amd64
	bin/repr-go roundtrip --dirs amd64
	bin/repr-go roundtrip --dirs linux/amd64
repr-go-roundtrip-text: ## mode :full prints the original text back, byte for byte (bin/repr-go roundtrip --text [--dirs])
	bin/repr-go roundtrip --text amd64
	bin/repr-go roundtrip --text linux/amd64
	bin/repr-go roundtrip --text --dirs amd64
	bin/repr-go roundtrip --text --dirs linux/amd64
repr-go-native-check: ## the native reader (bin/repr-go read's default) against the helper, its oracle, over every corpus: headers and trees, raw forms, the checker's annotations, the forms byte for byte (bin/repr-go native-check)
	bin/repr-go native-check
repr-java-roundtrip: ## Java -> forms -> Java -> forms over Clojure's Java, the samples, jdk/forms (bin/repr-java roundtrip)
	bin/repr-java roundtrip --corpus baseline,samples,jdk
repr-java-text: ## the same in mode :full: each Java file printed back byte for byte, javac's classes compared (bin/repr-java roundtrip --text-only)
	bin/repr-java roundtrip --corpus baseline,samples,jdk --text-only
repr-clojure-check: ## repr/clojure's unit tests; Clojure's suite translated against its digest and printed back (bin/repr-clojure check [--suite])
	bin/repr-clojure check
	bin/repr-clojure check --suite
repr-clojure-roundtrip: ## Clojure -> Arbace -> Clojure over the frozen clojure/, the suite, its libraries (.cljc back whole with --full); Arbace -> Clojure -> Arbace over arbace/ (bin/repr-clojure check --roundtrip)
	bin/repr-clojure check --roundtrip
repr-haskell-roundtrip: ## Haskell -> forms -> Haskell over GHC 9.14.1's boot libraries (41 packages, their .hsc, boot and Setup.lhs files): GHC's trees and lines (bin/repr-haskell roundtrip)
	bin/repr-haskell roundtrip
repr-haskell-iface: ## the same, then GHC's interfaces of the originals and the printed modules compiled, compared (bin/repr-haskell roundtrip --iface)
	bin/repr-haskell roundtrip --iface
repr-haskell-text: ## the same in mode :full: each module printed back byte for byte, GHC's trees of mode :full compared (bin/repr-haskell roundtrip --text-only)
	bin/repr-haskell roundtrip --text-only
repr-haskell-layout: ## the same forms printed by Haskell's layout rule, as a person writes them: GHC's trees and lines, then interfaces (bin/repr-haskell roundtrip --layout-only --iface)
	bin/repr-haskell roundtrip --layout-only --iface
repr-haskell-test: ## repr/haskell's cases on the records, no GHC: the reader's samples, the spec's worked example, mode :full, the layout layout, R5's and R6's cases (bin/repr-haskell test)
	bin/repr-haskell test
repr-haskell-native-check: ## the native reader (GHC 9.14.1's lexer, grammar and PostProcess in Arbace) against the helper over test/haskell/native-check.txt: trees, pragmas, forms (bin/repr-haskell native-check)
	bin/repr-haskell native-check
repr-haskell-target-probe: ## the derived installation's configure answers computed again on Arbace's C target (ci's checker, about an hour) against test/haskell/target/answers.edn (bin/repr-haskell-target probe --verify; the --full step haskell-target-probe)
	bin/repr-haskell-target probe --verify
repr-haskell-tables-check: ## the native parser's LALR(1) tables generated from GHC's Parser.y against Happy's in the tarball's Parser.hs (bin/repr-haskell tables --check)
	bin/repr-haskell tables --check
repr-haskell-rename-check: ## the front end's renamer (HF2) against GHC's: the rn dump over test/haskell/rename-check.txt (samples, ghc-internal modules, nofib programs) (bin/repr-haskell rename-check)
	bin/repr-haskell rename-check
repr-haskell-typecheck-check: ## the front end's elaborator (HF3) against GHC's types and desugared Core's evidence over test/haskell/typecheck's samples, with its negative control (bin/repr-haskell typecheck-check)
	bin/repr-haskell typecheck-check
repr-haskell-lib-stg: ## HF10's check: ghc-internal's modules desugared and made STG natively, judged against GHC's -O0 STG binding by binding, and programs run on their own STG (bin/repr-haskell lib-stg --run)
	bin/repr-haskell lib-stg --run

repr-haskell-lib-check-own: ## HF10-P3: ghc-internal compiled bottom-up on the front end's own interfaces, the interfaces judged against GHC's fact by fact, against test/haskell/lib-check-own-ghc-internal.edn (bin/repr-haskell lib-check --ifaces own --judge)
	bin/repr-haskell lib-check --ifaces own --judge test/haskell/lib-check-own-ghc-internal.edn

repr-haskell-lib-stg-own: ## HF10-P3: lib-stg on the own interfaces, and programs on the coherent -O0 sets without the merge (bin/repr-haskell lib-stg --ifaces own --run)
	bin/repr-haskell lib-stg --ifaces own --judge test/haskell/lib-stg-own-results.edn --run

repr-haskell-lib-check-own-base: ## HF10-P14: base compiled bottom-up on ghc-internal's own pool, judged against test/haskell/lib-check-own-base.edn (bin/repr-haskell lib-check --package base --ifaces own --judge; after repr-haskell-lib-check-own)
	bin/repr-haskell lib-check --package base --ifaces own --judge test/haskell/lib-check-own-base.edn

repr-haskell-lib-stg-own-base: ## HF10-P14: base's STG on the own interfaces against GHC's -O0 STG of base, judged against test/haskell/lib-stg-own-base-results.edn (bin/repr-haskell lib-stg --package base --ifaces own --judge)
	bin/repr-haskell lib-stg --package base --ifaces own --judge test/haskell/lib-stg-own-base-results.edn

repr-haskell-lib-check: ## HF9's measure as a recorded check: ghc-internal's modules through the front end against GHC's interfaces from the pack haskell-lib-ifaces-ghc-9.14.1, judged against test/haskell/lib-check-ghc-internal.edn (bin/repr-haskell lib-check --judge)
	bin/repr-haskell lib-check --judge test/haskell/lib-check-ghc-internal.edn
repr-haskell-lib-check-record: ## by hand at the oracle tier (GHC): the helper's iface2 verb's interfaces packed, then the measure recorded (bin/repr-haskell lib-check --live --record-pack --record)
	bin/repr-haskell lib-check --live --record-pack --record test/haskell/lib-check-ghc-internal.edn
repr-haskell-stg-check: ## HF5-HF6: the match compiler, the -O0 Simplifier, CorePrep and CoreToStg; desugared and simplified Core and STG against GHC's -O0, test/haskell/stg's programs run on hsi from Arbace's STG against GHC's output (bin/repr-haskell stg-check)
	bin/repr-haskell stg-check
repr-haskell-run-check: ## HF7's first light: the run corpus (test/haskell/eval's samples and synthetic programs) compiled by Arbace's front end alone and run on hsi, against GHC's recorded runs and test/haskell/run-check.edn (bin/repr-haskell run-check)
	bin/repr-haskell run-check
repr-haskell-run-check-nofib: ## HF3's second slice measured: the single-module nofib programs of test/haskell/run-check-nofib.txt by Arbace's front end on hsi, against test/haskell/ref-nofib.edn and test/haskell/run-check-nofib.edn (bin/repr-haskell run-check --nofib)
	bin/repr-haskell run-check --nofib
repr-haskell-test-oracle: ## the same cases with GHC reading the printed modules (class D; the oracle tier's haskell-test-oracle; bin/repr-haskell test --oracle)
	bin/repr-haskell test --oracle
repr-haskell-record-corpus: ## the corpus's originals dumped and parsed by the helper into the four packs, by hand (bin/repr-haskell record-corpus; REPR_HASKELL_ONLY_PACKAGES="P Q" some packages)
	bin/repr-haskell record-corpus
hsi-pins: ## Haskell's eval corpora: the testsuite tarball and nofib fetched by their pins, every corpus's measures against test/haskell/eval-corpora.edn (bin/hsi pins --check)
	bin/hsi pins --check
hsi-spec-check: ## doc/haskell/STG-SPEC.md's checklist against GHC 9.14.1's STG constructors (bin/hsi spec-check)
	bin/hsi spec-check
hsi-golden: ## queue 435: the testsuite's and nofib's golden files against their review (test/haskell/eval/golden/AREA.edn) and GHC's recorded runs, each with one byte changed failing (bin/hsi golden --oracle --control)
	bin/hsi golden --oracle --control
hsi-tests: ## the testsuite's all.T files read, its run tests listed in test/haskell/eval/testsuite-run.edn (bin/hsi tests)
	bin/hsi tests
hsi-dumps: ## the boot libraries and the samples compiled to STG forms by the helper, ABI hashes against the installed, read back, twice (bin/hsi dumps --samples --again; heavy: run by night)
	bin/hsi dumps --samples --again
hsi-record-libs: ## the boot libraries' STG dumped and packed into haskell-stg-libs, by hand (bin/hsi dumps --record; heavy: run by night)
	bin/hsi dumps --record
hsi-record-progs: ## the run corpora's programs' STG dumped by the helper and packed into haskell-stg-progs, by hand (bin/hsi check --live --dump-only --record-progs)
	bin/hsi check --live --dump-only --record-progs --corpus samples,synthetic,testsuite-core
hsi-generate: ## the synthetic corpus test/haskell/eval/synthetic/ against its generator (bin/hsi generate --check)
	bin/hsi generate --check
hsi-record-ref: ## GHC 9.14.1's -O0 runs of the run corpora into test/haskell/ref-ghc914.edn (bin/hsi record-ref)
	bin/hsi record-ref
hsi-build: ## hsi's light driver: go/arbace/hs printed by repr/go and built by TamaGo's go into .tmp/hsi/bin/hsi, profile-guided by test/haskell/hsi/hsi.pgo (bin/hsi build)
	bin/hsi build
hsi-pgo-record: ## the profile of hsi's profile-guided build recorded: test/haskell/hsi/pgo.txt's programs run with CPU profiles, merged into test/haskell/hsi/hsi.pgo (bin/hsi pgo --record)
	bin/hsi pgo --record
hsi-check: ## the samples and the synthetic corpus on hsi against test/haskell/ref-ghc914.edn, every non-pass in a class (bin/hsi check)
	bin/hsi check

hsi-check-core: ## the samples, the synthetic corpus and the testsuite's language core (701 run tests) on hsi, about 4 minutes (bin/hsi check --corpus samples,synthetic,testsuite-core)
	bin/hsi check --corpus samples,synthetic,testsuite-core

hsi-check-essential: ## GT8's list of Haskell's eval, test/haskell/hsi/essential.txt, on hsi (bin/hsi check --only @test/haskell/hsi/essential.txt)
	bin/hsi check --corpus samples,synthetic,testsuite-core --only @test/haskell/hsi/essential.txt

hsi-check-aot: ## HE8's AOT: the samples and the synthetic corpus compiled to Go over hsi's machine and run against test/haskell/ref-ghc914.edn and against hsi (bin/hsi check --aot)
	bin/hsi check --aot

hsi-check-aot-o1: ## HES74 (c): the essential list compiled from GHC's -O1 STG against GHC's -O1 runs, test/haskell/ref-ghc914-O1.edn (bin/hsi check --aot --opt O1)
	bin/hsi check --aot --opt O1 --corpus samples,synthetic,testsuite-core --only @test/haskell/hsi/essential.txt

hsi-record-ref-o1: ## GHC 9.14.1's -O1 runs of the run corpora into test/haskell/ref-ghc914-O1.edn, the compiled level's reference at -O1 (bin/hsi record-ref --opt O1)
	bin/hsi record-ref --opt O1

hsi-stubs-build: ## HES60's probe and stub writer (tools/hsdump/probe/StubProbe.hs) built by the host's ghc into .tmp/hsi/stubprobe (bin/hsi stubs-build)
	bin/hsi stubs-build

hsi-repl-session: ## HE7's REPL: test/haskell/repl/'s sessions through bin/hsi repl, stdout byte for byte against GHCi's recorded transcripts, and the negative control (bin/hsi repl-session)
	bin/hsi repl-session

hsi-primops: ## hsi's primops against GHC.Prim's 742 non-SIMD names (bin/hsi primops)
	bin/hsi primops

hsi-libm-check: ## hsi's port of musl's libm against the host's musl, bit for bit, function by function, and its negative control (bin/hsi libm-check)
	bin/hsi libm-check

hsi-runtime-check: ## hsi's runtime (go/arbace/hs, go/arbace/libm, the driver) printed from its :full Go forms and read again: the same forms (bin/hsi runtime check)
	bin/hsi runtime check
repr-rust-roundtrip: ## Rust -> forms -> Rust over std's five crates of rustc 1.99.1: rustc's trees and lines (bin/repr-rust roundtrip)
	bin/repr-rust roundtrip
repr-rust-iface: ## the same, then rustdoc's JSON of the five crates from the originals and from the printed files, compared without spans (bin/repr-rust roundtrip --iface)
	bin/repr-rust roundtrip --iface
repr-rust-text: ## std's five crates in mode :full, printed back to the original text byte for byte, and their trees (bin/repr-rust roundtrip --text-only)
	bin/repr-rust roundtrip --text-only
repr-rust-pretty: ## std's five crates' forms without positions printed in the pretty layout, their trees (bin/repr-rust roundtrip --pretty-only)
	bin/repr-rust roundtrip --pretty-only
repr-rust-behaviour: ## rustc's UI suite's run-pass programs run from their originals and their printed files in every layout, and against std built from its printed files (bin/repr-rust roundtrip --text --pretty --run --std rustc-1.99.1-ui)
	bin/repr-rust roundtrip --text --pretty --run --std rustc-1.99.1-ui
repr-rust-code: ## the lowered and code levels: std's five crates' HIR, MIR and objects built from the originals and from the printed files of every layout (bin/repr-rust roundtrip --text --pretty --code)
	bin/repr-rust roundtrip --text --pretty --code
repr-rust-all: ## every level over all five corpora: std, the rest of library/, the compiler, the pinned crate set, rustc's UI suite; then the behaviour level, the lowered and code levels (bin/repr-rust roundtrip --iface --text --pretty --run --code --std all)
	bin/repr-rust roundtrip --iface --text --pretty --run --code --std all
repr-rust-test: ## repr/rust's cases: the reader's samples, the spec's worked example and its round trip, the interface level's cases, mode :full's, the behaviour and code levels' (bin/repr-rust test)
	bin/repr-rust test
repr-rust-native-check: ## the native reader (rustc's lexer and parser ported to Arbace) against the helper: the samples' and a few dozen std files' dumps equal (bin/repr-rust native-check)
	bin/repr-rust native-check
repr-rust-native-errors: ## the native reader's first error of each file against rustc's (bin/repr-rust native-errors [--edition E] FILES=...)
	bin/repr-rust native-errors $(FILES)
repr-cpp-host-record: ## record g++ 15.2's and clang 23.1.5's answers under test/cpp/host/: predefined macros per standard, search lists, __has_* answers, sizes, libstdc++'s header digests (bin/repr-cpp host record)
	bin/repr-cpp host record
repr-cpp-host-check: ## the host's compilers still give test/cpp/host/'s answers and libstdc++'s headers their digests (bin/repr-cpp host check)
	bin/repr-cpp host check
repr-cpp-pins-check: ## test/cpp/corpora.edn's pins against the tarballs on the host, the compilers' with --oracle alone (bin/repr-cpp pins check)
	bin/repr-cpp pins check
repr-cpp-target-gen: ## Arbace's own C++ target: cpp/target/host/'s predefined macros, option deltas and __has_ answers made from c/target/abi.edn, cpp/target/dialect.edn and clang's half cpp/target/clang.edn (bin/repr-cpp target gen)
	bin/repr-cpp target gen
repr-cpp-target-verify: ## cpp/target/host/ is what bin/repr-cpp target gen makes (bin/repr-cpp target verify)
	bin/repr-cpp target verify
repr-cpp-target-oracle: ## cpp/target/host/'s answers against g++ 15.2's and clang 23's recorded ones, test/cpp/host (bin/repr-cpp target host-oracle; by hand)
	bin/repr-cpp target host-oracle
repr-cpp-record-dumps: ## CP247 (a): the dg check's dg-error dumps recorded by clang into the pack cxxdump-dg-error, by hand on a host with clang (bin/repr-cpp record-dumps dg-error)
	bin/repr-cpp record-dumps dg-error
repr-cpp-verify-dumps: ## the pack cxxdump-dg-error against clang afresh, SAMPLE=N (bin/repr-cpp verify-dumps dg-error; the oracle tier's)
	bin/repr-cpp verify-dumps dg-error $(if $(SAMPLE),--sample $(SAMPLE))
repr-cpp-cxxdump-build: ## build the oracle's filter tools/cxxdump into .tmp/repr-cpp/cxxdump (bin/repr-cpp cxxdump-build)
	bin/repr-cpp cxxdump-build
repr-cpp-cxxdump-test: ## go test of tools/cxxdump (bin/repr-cpp cxxdump-test)
	bin/repr-cpp cxxdump-test
repr-cpp-spec-check: ## every forms block of doc/cpp/SPEC.md reads with Arbace's reader (bin/repr-cpp spec-check)
	bin/repr-cpp spec-check

repr-cpp-c2j-check: ## repr/cpp's, repr/llvm's and the lowering's namespaces compiled by c2j alone, as the re-seed's build will compile them (the essential step cpp-c2j; bin/repr-cpp c2j-check)
	bin/repr-cpp c2j-check
repr-cpp-pp-check: ## repr/cpp's token check: the corpora's files lexed and preprocessed in C++ mode, judged by g++ -E's and clang's recorded answers (bin/repr-cpp pp-check; CORPUS=a,b SAMPLE=N)
	bin/repr-cpp pp-check $(if $(CORPUS),--corpus $(CORPUS)) $(if $(SAMPLE),--sample $(SAMPLE))
repr-cpp-ppref-build: ## the token checks' own reference: GCC 15.2.0's libcpp from the pinned tarball behind tools/ppref, built by Arbace's C++ into .tmp only (bin/repr-cpp ppref build; --native: the host's g++, the oracle tier's)
	bin/repr-cpp ppref build
repr-cpp-ppref-fidelity: ## the reference (its --native build, the host's g++) against g++ -E's and clang's recorded digests over the recorded samplings, every difference in the known file's :ref (bin/repr-cpp ppref fidelity; the oracle tier's)
	bin/repr-cpp ppref fidelity
repr-cpp-pp-record: ## g++ -E and clang's raw tokens run on the corpora's files, their digests and the host's option deltas rewritten (bin/repr-cpp pp-check --record --add-missing; CORPUS=a,b SAMPLE=N)
	bin/repr-cpp pp-check --record --add-missing $(if $(CORPUS),--corpus $(CORPUS)) $(if $(SAMPLE),--sample $(SAMPLE))
repr-cpp-cxxdump-check: ## the oracle's filter over a list of files, its numbers (bin/repr-cpp cxxdump-check LIST OUT; LIST=... OUT=...)
	bin/repr-cpp cxxdump-check $(LIST) $(OUT) --layouts
repr-cpp-roundtrip: ## repr/cpp's round trip in mode :lines over a list by its own judge: forms, print, forms again, mode :full byte for byte (--judge clang: the print's AST, the objects) (bin/repr-cpp roundtrip LIST WORK; LIST=... WORK=...)
	bin/repr-cpp roundtrip $(LIST) $(WORK)
repr-cpp-roundtrip-corpus: ## repr/cpp's round trip over a recorded list made by its key: CORPUS-every-N, CORPUS-all, CORPUS-essential, samples (bin/repr-cpp roundtrip-corpus KEY; KEY=...)
	bin/repr-cpp roundtrip-corpus $(KEY)
repr-cpp-pp-essential: ## the essential subset of C++'s token check (test/cpp/essential-read.txt: the lexical corpus, one g++.dg file of each class, three headers) (bin/repr-cpp pp-check --essential)
	bin/repr-cpp pp-check --essential
repr-cpp-roundtrip-essential: ## the essential subset of C++'s round trip (test/cpp/essential-print.txt, held to roundtrip-results/own/gxx-dg-essential.edn) and the samples (bin/repr-cpp roundtrip-corpus gxx-dg-essential, samples)
	bin/repr-cpp roundtrip-corpus gxx-dg-essential && bin/repr-cpp roundtrip-corpus samples
repr-cpp-pp-record-results: ## the token check's results, test/repr/cpp/pp-check-results.edn, at the recorded samplings (bin/repr-cpp pp-check --record-results, three runs)
	bin/repr-cpp pp-check --corpus cpp-lexical --record-results && bin/repr-cpp pp-check --corpus gxx-dg --sample 10 --record-results && bin/repr-cpp pp-check --corpus libstdcxx-headers --sample 8 --record-results
repr-llvm-roundtrip: ## repr/llvm's round trip over a list of IR files: forms, .ae text, print, forms again, clang -c's objects equal (bin/repr-llvm roundtrip LIST WORK; LIST=... WORK=...)
	bin/repr-llvm roundtrip $(LIST) $(WORK)

## MLIR's corpus (ML1, doc/mlir/CORPUS.md, doc/mlir/MLIR-SURVEY.md §10; bin/repr-mlir corpus)
.PHONY: mlir-corpus-src mlir-corpus-verify-src mlir-corpus-check mlir-corpus-passes mlir-corpus-passes-record mlir-corpus-list mlir-corpus-classify mlir-corpus-record
mlir-corpus-src: ## the pinned llvm-project tarball's parts MLIR's crop reads extracted into .tmp/mlir/src, unless current (bin/repr-mlir corpus src)
	bin/repr-mlir corpus src
mlir-corpus-verify-src: ## the extraction against the tarball's member list, file for file and size for size (bin/repr-mlir corpus src --verify)
	bin/repr-mlir corpus src --verify
mlir-corpus-check: ## the tarball's SHA-256 and SHA-512 against test/mlir/corpora.edn's pin and test/cpp/corpora.edn's, nothing extracted (bin/repr-mlir corpus check)
	bin/repr-mlir corpus check
mlir-corpus-passes: ## the registered passes and options scanned from the pinned sources against test/mlir/corpus-passes.edn (bin/repr-mlir corpus passes)
	bin/repr-mlir corpus passes
mlir-corpus-passes-record: ## the pass table rewritten from the pinned sources (bin/repr-mlir corpus passes --record)
	bin/repr-mlir corpus passes --record
mlir-corpus-list: ## the core tier's files and kinds, CORPUS=NAME another corpus (bin/repr-mlir corpus list)
	bin/repr-mlir corpus list $(CORPUS)
mlir-corpus-classify: ## every corpus's files split into sections and classified, judged against test/mlir/corpus-{tier.tsv,files.tsv,counts.edn}, the splitter's cases and the negative controls (bin/repr-mlir corpus classify)
	bin/repr-mlir corpus classify
mlir-corpus-record: ## the classification recorded into test/mlir/corpus-{tier.tsv,files.tsv,counts.edn} (bin/repr-mlir corpus classify --record)
	bin/repr-mlir corpus classify --record

## MLIR's reader and printer (ML3, doc/mlir/SPEC.md; bin/repr-mlir read|print|roundtrip|check)
.PHONY: mlir-read mlir-roundtrip mlir-roundtrip-record mlir-lex mlir-lex-record
mlir-read: ## one MLIR file read into MLIR forms in mode :full, FILE=PATH OUT=PATH.ae (bin/repr-mlir read --full FILE -o OUT)
	bin/repr-mlir read --full $(FILE) -o $(OUT)
mlir-roundtrip: ## the read level: every section of the core tier and the samples read in :full, printed back byte for byte, its generic print read again to the same forms, against test/mlir/read-results.edn, its classes and controls (bin/repr-mlir roundtrip)
	bin/repr-mlir roundtrip
mlir-roundtrip-record: ## the read level's rows recorded into test/mlir/read-results.edn (bin/repr-mlir roundtrip --record)
	bin/repr-mlir roundtrip --record
mlir-lex: ## the lexical level: every section's tokens and trivia printed back byte for byte, against test/mlir/lex-results.edn, with the census of the custom forms, test/mlir/custom-census.edn (bin/repr-mlir check --census)
	bin/repr-mlir check --census
mlir-lex-record: ## the lexical level's rows recorded into test/mlir/lex-results.edn (bin/repr-mlir check --record --census)
	bin/repr-mlir check --record --census

## MLIR's custom syntax (ML4, doc/mlir/FORMAT.md, doc/mlir/ASM-API.md; bin/repr-mlir asm-test)
.PHONY: mlir-asm-test
mlir-asm-test: ## the custom syntax API's unit cases: a toy dialect read, judged and printed, the errors' messages and the negative controls (bin/repr-mlir asm-test)
	bin/repr-mlir asm-test

## MLIR's dialect attributes and types (ML4, doc/mlir/ATTRS.md; bin/repr-mlir attrs)
.PHONY: mlir-attrs mlir-attrs-record
mlir-attrs: ## every dialect attribute and type of the core tier read by the dialects' parsers, printed and read again, against test/mlir/attrs-results.edn, with the controls of test/mlir/controls-attrs.edn (bin/repr-mlir attrs)
	bin/repr-mlir attrs
mlir-attrs-record: ## the attribute and type level recorded into test/mlir/attrs-results.edn (bin/repr-mlir attrs --record)
	bin/repr-mlir attrs --record

.PHONY: mlir-format-test
mlir-format-test: ## the declarative op format engine's unit cases: canonical prints against the tests' CHECK lines, custom and generic texts to the same forms, MLIR's messages, and the negative controls of test/mlir/controls-format.edn (bin/repr-mlir format-test)
	bin/repr-mlir format-test
.PHONY: mlir-ops-test
mlir-ops-test: ## track E1's ported ops (func, llvm, memref, vector, bufferization, arith.select): sections read and judged, the parsers' messages, the negative controls (bin/repr-mlir ops-test)
	bin/repr-mlir ops-test
.PHONY: mlir-verifier-census mlir-verifier-scan mlir-verifier-cases mlir-linalg-maps mlir-linalg-maps-check
mlir-verifier-census: ## ML6: the core tier's ops with a hand C++ verifier and the ports, against test/mlir/verifier-census.edn (bin/repr-mlir verifier-census)
	bin/repr-mlir verifier-census
mlir-verifier-scan: ## ML6: the core tier's sections judged by the ported verifiers against their expected errors, per dialect; a false positive fails (bin/repr-mlir verifier-scan)
	bin/repr-mlir verifier-scan
mlir-verifier-cases: ## ML6: the ported verifiers' cases and negative controls, test/mlir/ops-e1e/*.edn (bin/repr-mlir verifier-cases)
	bin/repr-mlir verifier-cases test/mlir/ops-e1e/*.edn
mlir-linalg-maps: ## the YAML named ops' indexing maps table mlir/linalg-named-maps.edn for the linalg verifiers (bin/repr-mlir linalg-named gen-maps)
	bin/repr-mlir linalg-named gen-maps
mlir-linalg-maps-check: ## the maps table generated again and compared byte for byte, with its negative control (bin/repr-mlir linalg-named check-maps)
	bin/repr-mlir linalg-named check-maps
.PHONY: mlir-ops-test-e2 mlir-linalg-named mlir-linalg-named-check
mlir-ops-test-e2: ## track E2's ported ops (scf, affine, linalg): sections read and judged, the built regions, the parsers' messages, the negative controls (bin/repr-mlir ops-test-e2)
	bin/repr-mlir ops-test-e2
mlir-linalg-named: ## Linalg's named ops' table mlir/linalg-named-ops.edn generated from the pinned YAML (bin/repr-mlir linalg-named gen)
	bin/repr-mlir linalg-named gen
mlir-linalg-named-check: ## the table generated again and compared byte for byte, with its negative control (bin/repr-mlir linalg-named check)
	bin/repr-mlir linalg-named check
.PHONY: mlir-ops-test-p
mlir-ops-test-p: ## track P's ported ops (the test dialect's, pdl, smt, wasmssa, tosa, omp, amdgpu, ml_program, sparse_tensor, shape, async, spirv C++ syntax): sections read and judged, the parsers' messages, the negative controls (bin/repr-mlir ops-test-p)
	bin/repr-mlir ops-test-p
.PHONY: mlir-print-check mlir-print-check-record
mlir-print-check: ## ML7: the canonical printer as mlir-opt, the parse-and-print files' lit verdicts against test/mlir/print-results.edn, their classes, the negative controls (bin/repr-mlir print-check)
	bin/repr-mlir print-check
mlir-print-check-record: ## the parse-and-print files' lit verdicts recorded into test/mlir/print-results.edn (bin/repr-mlir print-check --record)
	bin/repr-mlir print-check --record

## MLIR's bytecode (ML7, doc/mlir/BYTECODE.md; bin/repr-mlir bytecode)
.PHONY: mlir-bytecode-roundtrip mlir-bytecode-check mlir-bytecode-core mlir-bytecode-record mlir-bytecode-td
mlir-bytecode-td: ## mlir/bytecode-builtin.edn, mlir/bytecode-llvm.edn and mlir/bytecode-quant.edn regenerated from the pin's BuiltinDialectBytecode.td, LLVMDialectBytecode.td and QuantDialectBytecode.td, and mlir/bytecode-props.edn (the native properties' bytecode code) from its op records, compared byte for byte, each with its negative control (bin/repr-mlir bytecode td)
	bin/repr-mlir bytecode td
mlir-bytecode-roundtrip: ## the 34 .mlirbc of the pin read, written back byte for byte, their generic print read again to the same forms, against test/mlir/bytecode-results.edn, its classes and controls (bin/repr-mlir bytecode roundtrip)
	bin/repr-mlir bytecode roundtrip
mlir-bytecode-check: ## the RUN lines of test/Bytecode, Dialect/Builtin/Bytecode, the LLVM dialect's --verify-roundtrip tests and the pin's other bytecode tests simulated with FileCheck's verdicts, and the samples' and those tests' sections written to bytecode and read back (bin/repr-mlir bytecode check)
	bin/repr-mlir bytecode check
mlir-bytecode-core: ## the core tier's sections with no expected diagnostic written to bytecode and read back to the same forms, in seven processes (bin/repr-mlir bytecode check core-tier)
	bin/repr-mlir bytecode check core-tier
mlir-bytecode-record: ## the bytecode level's rows recorded into test/mlir/bytecode-results.edn: the files, the RUN lines, the text corpora at version 6 and 0-5 (bin/repr-mlir bytecode roundtrip --record, check --record)
	bin/repr-mlir bytecode roundtrip --record
	bin/repr-mlir bytecode check --record runs samples bytecode-tests core-tier
	for v in 0 1 2 3 4 5; do bin/repr-mlir bytecode check --record --version $$v samples bytecode-tests || exit 1; done

## MLIR's verifiers (ML6, doc/mlir/VERIFY.md; bin/repr-mlir diag)
.PHONY: mlir-diag-test mlir-diag-check mlir-diag-record
mlir-diag-test: ## the diagnostic verifier's unit cases (expected-* placed, matched and reported as -verify-diagnostics does), MLIR's own tests of it by their CHECK lines, the structural verifier's cases (test/mlir/verify_unit.ae), the negative controls (bin/repr-mlir diag test)
	bin/repr-mlir diag test
mlir-diag-check: ## the core tier's sections that expect errors and the valid ones: the reader's error and the structural verifier's diagnostics judged against their expected-* lines (a valid one: none), against test/mlir/diag-results.edn, its classes and controls (bin/repr-mlir diag check --verify expects valid)
	bin/repr-mlir diag check --verify expects valid
mlir-diag-record: ## the same, its rows recorded into test/mlir/diag-results.edn (bin/repr-mlir diag check --verify --record expects valid)
	bin/repr-mlir diag check --verify --record expects valid
rsi-samples: ## Rust's eval, RE3: rsi's samples (test/rust/eval/) lowered with std's lowered IR and run as the originals (bin/rsi lower-check on bin/rsi list --set samples)
	bin/rsi list --set samples -o .tmp/rsi/samples.tsv && bin/rsi lower-check .tmp/rsi/samples.tsv .tmp/rsi/samples
rsi-lower-check: ## Rust's eval, RE3: every 10th UI program built from its lowered IR with the lowered std (gcc -O0) and run as the original, against test/rust/divergences-lower.edn (bin/rsi lower-check)
	bin/rsi list --sample 10 -o .tmp/rsi/sample10.tsv && bin/rsi lower-check .tmp/rsi/sample10.tsv .tmp/rsi/sample10
rsi-lower-check-all: ## the same over all 3,718 UI programs, recorded into test/rust/lower-std-results.edn (a night's run; bin/rsi lower-check --record)
	bin/rsi list -o .tmp/rsi/all.tsv && bin/rsi lower-check .tmp/rsi/all.tsv .tmp/rsi/all --record
rsi-lower-check-native-all: ## RE2's native-std leg over all 3,718 UI programs, recorded into test/rust/lower-results.edn (bin/rsi lower-check --leg native --record)
	bin/rsi list -o .tmp/rsi/all.tsv && bin/rsi lower-check .tmp/rsi/all.tsv .tmp/rsi/all-native --leg native --record
rsi-std-build: ## std's sysroot built from the pinned rust-src (library/'s workspace) with its IR, against test/rust/runtime/ir.sha256 (bin/rsi std-build)
	bin/rsi std-build
rsi-std-record: ## GG5: std's IR at the pin packed as the oracle pack rust-std-ir, by hand where rustc is (bin/rsi std-record; std-build first)
	bin/rsi std-record
rsi-runtime-build: ## RE3: std's IR lowered, compiled by gcc -O0 and archived by crate with the pending-flag layer (bin/rsi runtime-build)
	bin/rsi runtime-build
rsi-runtime-ci: ## RE4: std's lowered units and the pending-flag layer read by repr/c as ci's library, with ci's ports (bin/rsi runtime-ci)
	bin/rsi runtime-ci
rsi-aot-lib: ## RES34: every unit of std's, musl's and the ports' libraries translated once by cf2g into its cached Go package, .tmp/ci-aot-lib/ (bin/rsi aot-lib)
	bin/rsi aot-lib
rsi-record-ref: ## RE4: the judge's runs (rustc 1.99.1 -O0 against std's build) of the samples and every 10th UI program recorded into test/rust/ref-rustc-1.99.1.edn (bin/rsi record-ref)
	bin/rsi record-ref --sample 10
rsi-check: ## RE4: the samples and every 10th UI program run on ci against the judge's runs, every non-pass in a class of test/rust/divergences.edn (bin/rsi check)
	bin/rsi check --sample 10
rsi-check-aot: ## RE4: the same compiled by cf2g (bin/rsi check --aot)
	bin/rsi check --aot --sample 10
rsi-check-all: ## RE4: every UI program on ci, recorded into test/rust/check-linux-amd64.edn with its times (a night's run; bin/rsi record-ref then bin/rsi check --record)
	bin/rsi record-ref && bin/rsi check --record
rsi-synthetic: ## RE5: the synthetic corpus's programs (test/rust/synthetic/) generated from test/rust/synthetic.edn and its templates (bin/rsi synthetic generate)
	bin/rsi synthetic generate
rsi-synthetic-check: ## RE5: the committed synthetic programs equal what the table and templates give, and their expected statuses the judge's runs (bin/rsi synthetic check, ref)
	bin/rsi synthetic check && bin/rsi synthetic ref
rsi-judge-test: ## RE5: the check's judge without ci: the judge's own runs pass, a changed output fails, the controls differ (bin/rsi judge-test)
	bin/rsi judge-test

rsi-shim-check: ## RIND2 (a): Arbace's own allocator shim against rustc's shim.ll of every program of the samples and synthetic IR packs, a crossed control (bin/rsi shim-check)
	bin/rsi shim-check
rust-front-corpus: ## RF1: the helper's mir, census and iface modes over the synthetic corpus and the samples, the new solver's MIR against the old's (bin/rust-front corpus)
	bin/rust-front corpus
rust-front-mir-check: ## RF2: each program's MIR forms read and printed back equal to rustc's -Zunpretty=mir text (bin/rust-front mir-check)
	bin/rust-front mir-check
rust-front-codegen-check: ## RF3: the no_std samples (test/rust/front/) through arbace.rust.back.codegen, each function against rustc's IR, then the run (bin/rust-front codegen-check)
	bin/rust-front codegen-check test/rust/front/a[1-57].rs
rust-front-coverage: ## RF3: the mono items rustc collects for the synthetic corpus and the samples, codegen'd and judged against rustc's IR, the refusals ranked (bin/rust-front coverage)
	bin/rust-front coverage test/rust/synthetic/*.rs test/rust/sample/space.rs test/rust/sample/shapes.rs test/rust/eval/*.rs test/rust/front/a*.rs
rust-front-collect: ## RF3: the collector slice's item set of each program against rustc's (bin/rust-front collect)
	bin/rust-front collect test/rust/synthetic/*.rs test/rust/sample/space.rs test/rust/sample/shapes.rs test/rust/eval/*.rs test/rust/front/a*.rs
rust-front-run-native: ## RF3: the synthetic programs the front codegens completely, run from its IR with the host's std, against rustc's runs (bin/rust-front run-native)
	for n in abort exit-code panic-assert panic-todo panic-unwrap-err trap; do bin/rust-front run-native test/rust/synthetic/$$n.rs || exit 1; done
rust-front-oracles: ## RF4-RF5: the helper's expanded crates, HIR paths' resolutions and std's names and macros for the corpus and samples (bin/rust-front front-oracles)
	bin/rust-front front-oracles
rust-front-expand-check: ## RF4: arbace.rust.front.expand's crates against rustc's expansion, per item (bin/rust-front expand-check)
	bin/rust-front expand-check
rust-front-resolve-check: ## RF5: arbace.rust.front.resolve over rustc's expanded crates and over ours, against rustc's resolutions per path (bin/rust-front resolve-check)
	bin/rust-front resolve-check && bin/rust-front resolve-check --ours
rust-front-hir-check: ## RF6: arbace.rust.front.lower and hir-pretty over rustc's expanded crates and over the pipeline, against rustc's -Zunpretty=hir text (bin/rust-front hir-check)
	bin/rust-front hir-check && bin/rust-front hir-check --ours
rust-front-collect-check: ## RF7: arbace.rust.front.collect (generics, types, signatures, clauses) over both inputs against the helper's iface (bin/rust-front collect-check)
	bin/rust-front collect-check && bin/rust-front collect-check --ours
rust-front-typeck-check: ## RF9: arbace.rust.front.typeck (expressions' types and adjustments, bindings) over both inputs against the helper's typeck (bin/rust-front typeck-check)
	bin/rust-front typeck-check && bin/rust-front typeck-check --ours
rust-front-build-check: ## RF10: our built MIR (THIR and MIR building over the pipeline) against rustc's -Zdump-mir=built for the no_std samples (bin/rust-front build-check)
	bin/rust-front build-oracles && bin/rust-front build-check a1 a2 a3 a4 a5 a6 a7
rust-front-pass-check: ## RF10 (third, fourth slices): our bodies through the passes to runtime MIR (PromoteTemps, CleanupPostBorrowck, ElaborateDrops, ... SimplifyCfg-pre-optimizations), each pass against rustc's MIR after it (BUILD_PASS=SimplifyCfg-pre-optimizations bin/rust-front build-check)
	BUILD_PASS=SimplifyCfg-pre-optimizations bin/rust-front build-check a1 a2 a3 a4 a5 a6 a7
rust-front-capture-check: ## RF10/RFP20: the closures' kinds and captures (the port of upvar.rs) against the helper's --captures (bin/rust-front capture-check)
	bin/rust-front capture-oracles && bin/rust-front capture-check
rust-front-run-built: ## RF10, RFP23 (b): test/rust/front/a*.rs run from Arbace's MIR on ci, the records from the pack rust-front-mono, rustc, rustdoc, cargo and the C compilers stubbed (bin/rust-front run-built)
	bin/rust-front run-built
rust-front-essential: ## RFP24 (b), RFP27 (a), RFP30 (a), RFP36 (c), RFP40 (c): the essential step rust-front-essential: build-check, the pass judge, capture-check, run-built as one session with mono-check, from the packs, no helper (bin/rust-front essential)
	bin/rust-front essential
rust-front-records-make: ## RFP23 (b): the front end's oracle packs rust-front-{std,built,captures,mono} made by the helper, by hand on the host with rustc (bin/rust-front records make)
	bin/rust-front records make
rust-front-records-verify: ## RFP23 (b): the packs against the live helper, with each kind's crossed pair (bin/rust-front records verify; the oracle tier's rust-front-records-verify)
	bin/rust-front records verify
rust-front-rsi-build: ## RF11: rsi's samples and synthetic corpus from the front end's own MIR, the cases it builds listed (bin/rust-front rsi-build)
	bin/rust-front rsi-build
rust-front-rsi-native: ## RF11, by hand: rsi-build's own programs linked with rsi's std by rustc (the native leg) against the judge's runs (bin/rust-front rsi-native)
	bin/rust-front rsi-native
rsi-check-front-own: ## RF11: bin/rsi check over the samples and the synthetic corpus, the front end's codegen units where it builds them (bin/rsi check --front own)
	bin/rsi check --front own --corpus samples,synthetic
rsi-check-essential: ## RE5: the essential programs (test/rust/essential.txt) on ci against the judge's runs (bin/rsi check --essential)
	bin/rsi check --essential
rsi-divergences: ## RE4: the recorded check's non-passes by class (bin/rsi divergences [--aot])
	bin/rsi divergences
cppi-lower-check: ## C++'s lowering over a list: the IR, its LLVM forms' round trip, the lowered C compiled by gcc -O0, linked with the lowered runtime and run as the original, against test/cpp/lower-known.edn (bin/cppi lower-check LIST WORK; LIST=... WORK=...)
	bin/cppi lower-check $(LIST) $(WORK)
cppi-lower-corpus: ## C++'s lowering check over a recorded list of test/cpp/lower-results.edn by its key: samples, libstdcxx-every-15th (bin/cppi lower-corpus KEY; KEY=...)
	bin/cppi lower-corpus $(KEY)
cppi-lower-essential: ## the essential subset of C++'s lowering check (test/cpp/essential-lower.txt: 6 programs, the negative control's pair) (bin/cppi lower-essential)
	bin/cppi lower-essential
cpp-essential: ## C++'s essential subsets, as the gate's chain cpp-essential runs them: tokens, round trip, lowering, run on ci and compiled (bin/repr-cpp, bin/cppi)
	bin/repr-cpp pp-check --essential && bin/repr-cpp roundtrip-corpus gxx-dg-essential && bin/repr-cpp roundtrip-corpus samples && bin/cppi lower-essential && bin/cppi check --only test/cpp/essential-check.txt && bin/cppi check --aot --only test/cpp/essential-check.txt
cppi-run: ## a C++ file compiled to IR by the oracle, lowered, built by ci with the lowered runtime and musl, run on ci (bin/cppi run FILE; FILE=...)
	bin/cppi run $(FILE)
cppi-runtime-ci: ## the lowered runtime's units read by repr/c as ci's library, .tmp/cppi/runtime/ci (bin/cppi runtime-ci)
	bin/cppi runtime-ci
cppi-record-ref: ## g++ 15.2's -O0 runs of the C++ run corpora recorded, test/cpp/ref-gxx15.edn (bin/cppi record-ref; ARGS=--corpus ...)
	bin/cppi record-ref $(ARGS)
cppi-check: ## C++'s run check on ci: the run corpora lowered and run on ci against g++'s runs, every non-pass in a class of test/cpp/divergences.edn (bin/cppi check, default samples,runtime; ARGS=--corpus gxx-dg-run --sample 25 [--record]: the sampling's own record check-every-25, --only ..., --record)
	bin/cppi check $(ARGS)
cppi-check-aot: ## C++'s AOT check: the same programs translated by cf2g and built by TamaGo's go, against g++'s runs and test/cpp/divergences-aot.edn (bin/cppi check --aot; ARGS=...)
	bin/cppi check --aot $(ARGS)
cppi-route-compare: ## the runs' routes compared, CPPI_ROUTE=clang against auto, on the same programs; fails when auto loses a pass (bin/cppi route-compare; CORPUS=a,b SAMPLE=N AOT=1)
	bin/cppi route-compare $(if $(AOT),--aot) $(if $(CORPUS),--corpus $(CORPUS)) $(if $(SAMPLE),--sample $(SAMPLE))
cppi-divergences: ## the recorded C++ run check judged against its classes (bin/cppi divergences)
	bin/cppi divergences
cppi-divergences-aot: ## the recorded C++ AOT check judged against its classes (bin/cppi divergences --aot)
	bin/cppi divergences --aot
.PHONY: repr-mlir-linalg-yaml repr-mlir-linalg-yaml-check repr-mlir-linalg-yaml-record repr-mlir-linalg-yaml-lit repr-mlir-linalg-yaml-oracle
repr-mlir-linalg-yaml: ## Linalg's named ops' ODS text from their YAML, the port of mlir-linalg-ods-yaml-gen (bin/repr-mlir ods linalg-yaml [-o FILE]; OUT=...)
	bin/repr-mlir ods linalg-yaml $(if $(OUT),-o $(OUT))
repr-mlir-linalg-yaml-check: ## the generated .td and .cpp.inc against test/mlir/linalg-yamlgen.sha256, the ops, the templates and the negative controls (bin/repr-mlir ods linalg-yaml --check)
	bin/repr-mlir ods linalg-yaml --check
repr-mlir-linalg-yaml-record: ## the generated outputs' digests and op names recorded into test/mlir/ (bin/repr-mlir ods linalg-yaml --record)
	bin/repr-mlir ods linalg-yaml --record
repr-mlir-linalg-yaml-lit: ## the generator's lit test by its own CHECK lines, with its controls (bin/repr-mlir ods linalg-yaml --lit; LINALG_YAML_FILECHECK=...)
	bin/repr-mlir ods linalg-yaml --lit
repr-mlir-linalg-yaml-oracle: ## by hand: llvm-tblgen reads LinalgStructuredOps.td with the generated .td, judged against the OpDSL's definitions (bin/repr-mlir ods linalg-yaml --oracle)
	bin/repr-mlir ods linalg-yaml --oracle
.PHONY: mlir-ods-gen mlir-ods-check mlir-ods-oracle mlir-ods-directive
mlir-ods-gen: ## MLIR's ODS table mlir/ods.edn made afresh from the pinned mlir/include and the test dialect (bin/repr-mlir ods gen)
	bin/repr-mlir ods gen
mlir-ods-check: ## mlir/ods.edn regenerated, byte for byte, and its negative controls (bin/repr-mlir ods check)
	bin/repr-mlir ods check
mlir-ods-oracle: ## by hand: every .td read alone by llvm-tblgen --dump-json and by Arbace's TableGen, field for field, against test/mlir/ods-oracle-results.edn, with its control (bin/repr-mlir ods oracle [--record]; RECORD=1)
	bin/repr-mlir ods oracle $(if $(RECORD),--record)
mlir-ods-directive: ## OpenMP's and OpenACC's common .td (mlir-tblgen --gen-directive-decl, arbace.mlir.directive) against test/mlir/directive-gen.sha256, with its negative controls (bin/repr-mlir ods directive --check [--record])
	bin/repr-mlir ods directive $(if $(RECORD),--record,--check)
.PHONY: mlir-ods-examples-gen mlir-ods-examples-check mlir-tools-test
mlir-ods-examples-gen: ## the ODS tables of mlir/examples' own dialects, mlir/ods-examples/NAME.edn, one a chapter (bin/repr-mlir ods-examples gen)
	bin/repr-mlir ods-examples gen
mlir-ods-examples-check: ## mlir/ods-examples/ regenerated, byte for byte, the keys shared with mlir/ods.edn the same, and its negative controls (bin/repr-mlir ods-examples check)
	bin/repr-mlir ods-examples check
mlir-tools-test: ## the registry of the tool a RUN line names (toyc-chN, transform-opt-chN): its cases and negative controls (bin/repr-mlir tools-test)
	bin/repr-mlir tools-test
.PHONY: mlir-preds-gen mlir-preds-check mlir-preds-cases mlir-preds-test
mlir-preds-gen: ## MLS7's predicate table mlir/preds.edn made afresh from mlir/ods.edn and the hand table mlir/preds-hand.edn (bin/repr-mlir preds gen)
	bin/repr-mlir preds gen
mlir-preds-check: ## mlir/preds.edn regenerated, byte for byte, and its table controls (bin/repr-mlir preds check)
	bin/repr-mlir preds check
mlir-preds-cases: ## each mapped predicate's positive and negative value found among the reader's forms, against test/mlir/preds-cases.edn (bin/repr-mlir preds cases [--record]; RECORD=1)
	bin/repr-mlir preds cases $(if $(RECORD),--record)
mlir-preds-test: ## the cases judged on the table, each swapped as its negative control, and the controls, against test/mlir/preds-results.edn (bin/repr-mlir preds test [--record]; RECORD=1)
	bin/repr-mlir preds test $(if $(RECORD),--record)
.PHONY: mlir-affine-check
mlir-affine-check: ## AffineExpr's simplification (arbace.repr.mlir.affine-simplify) judged by the tests' CHECK lines, AffineExprTest.cpp's assertions and the stride test, with its negative controls, against test/mlir/affine-results.edn (bin/repr-mlir affine check [--record]; RECORD=1)
	bin/repr-mlir affine check $(if $(RECORD),--record)
.PHONY: mlir-verify-ods
mlir-verify-ods: ## ML6's ODS half (arbace.mlir.verify-ods) judged by the core tier's expected-* directives, 0 false positives on the valid sections, with its negative controls, against test/mlir/verify-ods-results.edn (bin/repr-mlir verify-ods check [--record]; RECORD=1)
	bin/repr-mlir verify-ods check $(if $(RECORD),--record)
.PHONY: mlir-eval mlir-eval-record mlir-eval-build
mlir-eval: ## ML8, mliri: MLIR's Integration tests run at their own level by the light driver go/arbace/mliri, judged by their CHECK lines, against test/mlir/eval-results.edn and eval-beside.edn, the classes and the negative controls (doc/mlir/MLIRI.md; bin/repr-mlir eval)
	bin/repr-mlir eval
mlir-eval-record: ## mliri's rows recorded into test/mlir/eval-results.edn and test/mlir/eval-beside.edn (bin/repr-mlir eval --record)
	bin/repr-mlir eval --record
mlir-eval-build: ## mliri's light driver built by TamaGo's go into .tmp/mliri/mliridriver, unless current (bin/repr-mlir eval build)
	bin/repr-mlir eval build
.PHONY: mlir-synth-gen mlir-synth-check mlir-synth-eval mlir-synth-eval-record mlir-synth-aot mlir-synth-aot-record
mlir-synth-gen: ## ML8, MLIR's synthetic corpus: test/mlir/synth/FAMILY/*.mlir written by its generator, every CHECK line computed from the ops' definitions at llvmorg-23.1.5, not from a run (doc/mlir/SYNTH.md; bin/repr-mlir synth gen)
	bin/repr-mlir synth gen
mlir-synth-check: ## the synthetic corpus generated afresh into .tmp/mlir-synth/gen and compared with the committed one byte for byte (bin/repr-mlir synth gen --check)
	bin/repr-mlir synth gen --check
mlir-synth-eval: ## the synthetic corpus run by mliri's light driver, judged by its CHECK lines, against test/mlir/synth-results.edn, the classes of test/mlir/divergences-synth.edn and the negative controls of test/mlir/controls-synth.edn (bin/repr-mlir synth eval)
	bin/repr-mlir synth eval
mlir-synth-eval-record: ## the synthetic corpus's rows recorded into test/mlir/synth-results.edn (bin/repr-mlir synth eval --record)
	bin/repr-mlir synth eval --record
mlir-synth-aot: ## the synthetic corpus at AOT: each program compiled by m2g and built by Go, its run judged by its CHECK lines and equal to mliri's (status, stdout's digest), against test/mlir/synth-aot-results.edn, test/mlir/divergences-synth-aot.edn and test/mlir/controls-synth-aot.edn (bin/repr-mlir synth eval --aot)
	bin/repr-mlir synth eval --aot
mlir-synth-aot-record: ## the synthetic corpus's AOT rows recorded into test/mlir/synth-aot-results.edn (bin/repr-mlir synth eval --aot --record)
	bin/repr-mlir synth eval --aot --record
.PHONY: mlir-eval-aot mlir-eval-aot-essential mlir-eval-aot-record mlir-m2g-check mlir-m2g-gen
mlir-eval-aot: ## ML10, m2g: the eval programs compiled to Go (each module's regions written, every other op its case from mliri's generated table) and built by TamaGo's go, each run judged by its CHECK lines and held equal to eval's, against test/mlir/eval-aot-results.edn, the classes and the controls (doc/mlir/MLIRI.md §9; bin/repr-mlir eval --aot)
	bin/repr-mlir eval --aot
mlir-eval-aot-essential: ## m2g's essential subset, test/mlir/eval-aot-essential.txt (bin/repr-mlir eval --aot --essential)
	bin/repr-mlir eval --aot --essential
mlir-eval-aot-record: ## m2g's rows recorded into test/mlir/eval-aot-results.edn (bin/repr-mlir eval --aot --record)
	bin/repr-mlir eval --aot --record
mlir-m2g-check: ## m2g's case table go/arbace/mliri/m2gcases.ae made again from mliri's sources and compared, with its negative controls (bin/repr-mlir eval m2g check)
	bin/repr-mlir eval m2g check
mlir-m2g-gen: ## m2g's case table made from mliri's sources and written into go/arbace/mliri/m2gcases.ae (bin/repr-mlir eval m2g gen)
	bin/repr-mlir eval m2g gen

.PHONY: mlir-print mlir-bytecode-versions mlir-essential mlir-reap-rows
mlir-print: ## one file of MLIR forms printed back to MLIR, FILE=PATH.ae OUT=PATH (--full: the original byte for byte; bin/repr-mlir print --full FILE -o OUT)
	bin/repr-mlir print --full $(FILE) -o $(OUT)
mlir-bytecode-versions: ## the samples' and Bytecode tests' sections written at bytecode versions 0-5 and read back, against test/mlir/bytecode-results.edn (bin/repr-mlir bytecode check --version N samples bytecode-tests)
	for v in 0 1 2 3 4 5; do bin/repr-mlir bytecode check --version $$v samples bytecode-tests || exit 1; done
mlir-essential: ## ML11, write-ahead: MLIR's essential chain as the gate runs it (test/gate/crops/mlir.edn's mlir-essential; doc/mlir/ROW.md): the read and diag subsets, FileCheck's self-check, m2g's essential programs, with their controls
	bin/repr-mlir corpus src && bin/repr-mlir roundtrip --only test/mlir/essential-read.txt --controls test/mlir/essential-read-controls.txt && bin/repr-mlir diag check --verify --only test/mlir/essential-diag.txt expects valid && bin/filecheck self-check && bin/repr-mlir eval --aot --essential
mlir-reap-rows: ## ML11, write-ahead: test/mlir/runner-results.edn as bin/reap reads it, test/mlir/runner-reap.edn (DECISION 633-D15; CHECK=1: held to its regeneration, its controls; bin/repr-mlir reap-rows [--check])
	bin/repr-mlir reap-rows $(if $(CHECK),--check)
repr-asm-extract: ## repr/asm's corpora (musl 1.2.6's x86-64 and aarch64 .s, llvm/test's MC/AsmParser, MC/X86 and MC/AArch64, libgcc's aarch64 .S) out of their pinned tarballs (bin/repr-asm corpus extract)
	bin/repr-asm corpus extract
repr-asm-pins: ## the assembly crops' pins: each tarball of test/asm/corpora.edn against its SHA-256, nothing extracted (bin/repr-asm corpus check; bin/gate --pins)
	bin/repr-asm corpus check
repr-asm-ensure: ## repr/asm's corpora extracted once for test/asm/corpora.edn's content, under a lock (bin/repr-asm corpus ensure; the gate's steps)
	bin/repr-asm corpus ensure
asm-amd64-essential: ## the x86-64 assembly crop's essential gate steps by hand (AX10): the round trip of musl and MC/AsmParser, the run check, the object check of musl and the synthetic files (test/gate/crops/asm.edn)
	bin/repr-asm corpus ensure && bin/repr-asm roundtrip musl mc-asmparser && bin/repr-asm run-check && bin/repr-asm object-check musl && bin/repr-asm object-check synthetic
asm-arm64-essential: ## the arm64 assembly crop's essential gate steps by hand (AX10, AR4): the arm64 round trip, encode check, object checks, object verdict, run check, a64i's check and its table check (test/gate/crops/asm.edn)
	bin/repr-asm corpus ensure && bin/repr-asm --arch arm64 roundtrip && bin/repr-asm --arch arm64 encode-check && bin/repr-asm --arch arm64 object-check && bin/repr-asm --arch arm64 object-check mc-aarch64-obj && bin/repr-asm --arch arm64 object-verdict && bin/repr-asm --arch arm64 run-check && bin/a64i check --essential && bin/a64i table-check
asm-essential: asm-amd64-essential asm-arm64-essential ## both assembly crops' essential steps by hand (AX10)
repr-asm-lists: ## repr/asm's corpus lists, split-file parts and RUN-line flags (bin/repr-asm [--arch ARCH] corpus lists; ARCH=amd64|arm64|riscv64)
	bin/repr-asm $(if $(ARCH),--arch $(ARCH)) corpus lists
repr-asm-read: ## an assembly file's forms as .ae text, mode :full (bin/repr-asm read --full FILE; FILE=..., ARCH=amd64|arm64|riscv64, SYNTAX=att|gnu|apple|plan9|dis)
	bin/repr-asm $(if $(ARCH),--arch $(ARCH)) read $(if $(SYNTAX),--syntax $(SYNTAX)) --full $(FILE)
repr-asm-print: ## an .ae text of assembly forms printed back, its layer kept (bin/repr-asm print --full FILE; FILE=...)
	bin/repr-asm print --full $(FILE)
repr-asm-roundtrip: ## repr/asm's amd64 round trip over its corpora against test/asm/roundtrip-results-amd64.edn, the classes and the negative controls (bin/repr-asm roundtrip [CORPUS...]; CORPORA=...)
	bin/repr-asm roundtrip $(CORPORA)
repr-asm-record: ## repr/asm's amd64 round trip recorded into test/asm/roundtrip-results-amd64.edn (bin/repr-asm roundtrip --record [CORPUS...]; CORPORA=...)
	bin/repr-asm roundtrip --record $(CORPORA)
repr-asm-roundtrip-arm64: ## repr/asm's arm64 round trip (GNU, Apple's spelling, Plan 9 lexically) against test/asm/roundtrip-results-arm64.edn, its classes and controls (bin/repr-asm --arch arm64 roundtrip [CORPUS...]; CORPORA=...)
	bin/repr-asm --arch arm64 roundtrip $(CORPORA)
repr-asm-record-arm64: ## repr/asm's arm64 round trip recorded into test/asm/roundtrip-results-arm64.edn (bin/repr-asm --arch arm64 roundtrip --record [CORPUS...]; CORPORA=...)
	bin/repr-asm --arch arm64 roundtrip --record $(CORPORA)
repr-asm-roundtrip-riscv64: ## repr/asm's riscv64 round trip (GNU, Mach-O's spelling, llvm-mc's disassembler input, Plan 9 lexically; RV1) against test/asm/roundtrip-results-riscv64.edn, its classes and controls (bin/repr-asm --arch riscv64 roundtrip [CORPUS...]; CORPORA=...)
	bin/repr-asm --arch riscv64 roundtrip $(CORPORA)
repr-asm-record-riscv64: ## repr/asm's riscv64 round trip recorded into test/asm/roundtrip-results-riscv64.edn (bin/repr-asm --arch riscv64 roundtrip --record [CORPUS...]; CORPORA=...)
	bin/repr-asm --arch riscv64 roundtrip --record $(CORPORA)
repr-asm-go-riscv64: ## riscv64's Go side (RV3, RV4): Go's testdata encoded by obj/riscv's forms, rv-go assembled beside Go's asm, riscv64asm's decoding and re-encoding (bin/repr-asm --arch riscv64 go-encode-check, go-std-check, go-decode-check)
	bin/repr-asm --arch riscv64 go-encode-check && bin/repr-asm --arch riscv64 go-std-check && bin/repr-asm --arch riscv64 go-decode-check
repr-asm-table: ## amd64's instruction table asm/amd64/table.edn generated from llvm-project 23.1.5's X86 .td files by Arbace's TableGen (bin/repr-asm table gen)
	bin/repr-asm table gen
repr-asm-table-check: ## amd64's instruction table regenerated and compared with asm/amd64/table.edn byte for byte (bin/repr-asm table check)
	bin/repr-asm table check
repr-asm-encode-check: ## amd64's encoder and printer: MC/X86's stated encodings and CHECK texts judged by their own CHECK lines against test/asm/encode-results-amd64.edn, the classes and the controls (bin/repr-asm encode-check [CORPUS...]; CORPORA=...)
	bin/repr-asm encode-check $(CORPORA)
repr-asm-encode-record: ## amd64's encoding check recorded into test/asm/encode-results-amd64.edn (bin/repr-asm encode-check --record [CORPUS...]; CORPORA=...)
	bin/repr-asm encode-check --record $(CORPORA)
repr-asm-print-oracle: ## the oracle tier's, by hand: amd64's printed instructions against the host's llvm-mc 23.1.5, file by file (bin/repr-asm print-oracle)
	bin/repr-asm print-oracle
repr-asm-object: ## amd64's object assembler: FILE assembled into an ELF64 object as llvm-mc -filetype=obj writes it (bin/repr-asm object FILE OUT; FILE=..., OUT=...)
	bin/repr-asm object $(FILE) $(OUT)
repr-asm-object-check: ## amd64's objects judged against llvm-mc 23.1.5's recorded ones (musl, synthetic, mc-x86-obj) against test/asm/object-results-amd64.edn, the classes and the controls (bin/repr-asm object-check [CORPUS...]; CORPORA=...)
	bin/repr-asm object-check $(CORPORA)
repr-asm-object-verdict: ## queue 337: MC/X86's object tests object-check leaves out, each object run's CHECK lines held to Arbace's view of Arbace's object (llvm-objdump -d decoded and printed by Arbace), against test/asm/objverdict-results-amd64.edn, the classes and the controls (bin/repr-asm object-verdict)
	bin/repr-asm object-verdict
repr-asm-object-verdict-record: ## queue 337: the x86-64 object verdict recorded into test/asm/objverdict-results-amd64.edn (bin/repr-asm object-verdict --record)
	bin/repr-asm object-verdict --record
repr-asm-backend-check: ## queue 337: asm/amd64/backend.edn (X86AsmBackend's TableGen facts: the processors' NOP features, the branch flags) regenerated from X86.td and compared (bin/repr-asm backend check)
	bin/repr-asm backend check
repr-asm-object-record: ## amd64's object check recorded into test/asm/object-results-amd64.edn (bin/repr-asm object-check --record [CORPUS...]; CORPORA=...)
	bin/repr-asm object-check --record $(CORPORA)
repr-asm-object-oracle: ## the oracle tier's, by hand: a corpus's objects recorded by the host's llvm-mc 23.1.5 into test/asm/records/ and pinned (bin/repr-asm object-record CORPUS; CORPUS=musl|synthetic|mc-x86-obj)
	bin/repr-asm object-record $(CORPUS)
repr-asm-link: ## Arbace's static linker: ELF64 objects linked into a static x86-64 executable as lld lays one out (bin/repr-asm link OBJS... -o OUT; OBJS=..., OUT=...)
	bin/repr-asm link $(OBJS) -o $(OUT)
repr-asm-link-dump: ## an executable read back canonically: entry, segments, sections, symbols (bin/repr-asm link-dump EXE; EXE=...)
	bin/repr-asm link-dump $(EXE)
repr-asm-run-check: ## test/asm/run/'s programs assembled and linked by Arbace, run by the CPU and judged by their own verdicts, against test/asm/run-results-amd64.edn, the classes and the controls (bin/repr-asm run-check)
	bin/repr-asm run-check
repr-asm-run-record: ## the run check recorded into test/asm/run-results-amd64.edn (bin/repr-asm run-check --record)
	bin/repr-asm run-check --record
repr-asm-link-oracle: ## the oracle tier's, by hand: the host's ld (ld.lld when present, else ld.bfd) links the run check's objects, runs and canonical views compared (bin/repr-asm link-oracle)
	bin/repr-asm link-oracle
repr-asm-decode: ## amd64's decoder (LLVM's X86 disassembler rebuilt from the table): bytes decoded and printed as llvm-mc --disassemble prints them (bin/repr-asm decode MODE HEX...; MODE=16|32|64, HEX=...)
	bin/repr-asm decode $(or $(MODE),64) $(HEX)
repr-asm-decode-object: ## an ELF64 object's code sections decoded and printed (bin/repr-asm decode-object OBJ; OBJ=...)
	bin/repr-asm decode-object $(OBJ)
repr-asm-decode-check: ## amd64's decoder judged with no llvm-mc: MC/Disassembler/X86's tests by their own CHECK lines, MC/X86's met encodings decoded back, musl's objects read back to their instructions, against test/asm/decode-results-amd64.edn, the classes and the controls (bin/repr-asm decode-check [LEVEL...]; LEVELS=dis|rt|obj)
	bin/repr-asm decode-check $(LEVELS)
repr-asm-decode-record: ## the decode check recorded into test/asm/decode-results-amd64.edn (bin/repr-asm decode-check --record [LEVEL...]; LEVELS=...)
	bin/repr-asm decode-check --record $(LEVELS)
a64i-light: ## a64i, arm64's machine (AR5): its light driver built alone by TamaGo's go into .tmp/a64i/a64i (bin/a64i light)
	bin/a64i light
a64i-run: ## a static arm64 executable run on a64i (bin/a64i run [--forms FORMS] EXE [ARG...]; EXE=..., ARGS=...)
	bin/a64i run $(EXE) $(ARGS)
a64i-trace: ## the lockstep against this arm64 CPU: MODE=sys, step or bisect (bin/a64i trace --mode MODE EXE; EXE=...)
	bin/a64i trace --mode $(or $(MODE),sys) $(EXE)
a64i-check: ## test/asm/run-arm64/'s and test/asm/a64i/'s programs on a64i from their forms (eval) and bytes (AOT), the forms against the decoded words, on arm64 the CPU's runs and the lockstep, with the controls (bin/a64i check)
	bin/a64i check
a64i-record: ## a64i's check recorded into test/asm/a64i-results-arm64.edn (bin/a64i check --record)
	bin/a64i check --record
a64i-table-check: ## goi's checker over a64i's packages in linux/arm64, the package header's :init-order held to it, with its control (bin/a64i table-check; ARS70 (a))
	bin/a64i table-check
a64i-go-check: ## real Go programs (test/asm/a64i-go/) built for linux/arm64 by TamaGo's go and run on a64i to their end, judged by their own output (bin/a64i go-check; AR19)
	bin/a64i go-check

a64i-go-tools: ## gofmt and go vet's analyzers (test/asm/a64i-go/gofmt, vet) built from GOROOT for linux/arm64 and run on a64i over a fixed input set, judged against this M2's runs (bin/a64i go-check --tools gofmt vet; AR21; the gate's a64i-go-tools)
	bin/a64i go-check --tools gofmt vet
a64i-go-compile: ## cmd/compile, cmd/asm, cmd/pack and cmd/link (test/asm/a64i-go/compile) built from GOROOT for linux/arm64 and run on a64i over a fixed module, the objects and the linked program judged against this M2's runs, the program run on a64i (bin/a64i go-check --tools compile; AR22, AR23, ARS92 (a); the gate's a64i-go-compile)
	bin/a64i go-check --tools compile
a64i-goroot-check: ## goi's GOROOT/test corpus (its linux record's run, rundir, buildrundir and runindir programs) built for linux/arm64 and run on this arm64 CPU and on a64i, a64i's run equal to the CPU's and the CPU's the golden .out (bin/a64i goroot-check; AR24)
	bin/a64i goroot-check
.PHONY: asm-riscv64-essential rv64i-light rv64i-run rv64i-check rv64i-record rv64i-decode-check rv64i-gen rv64i-gen-check rv64i-linux-check rv64i-synth rv64i-synth-record rv64i-fp-check rv64i-fp-record rv64i-go-check rv64i-go-tools rv64i-go-record rv64i-goroot-check rv64i-goroot-record
asm-riscv64-essential: ## the riscv64 assembly crop's essential gate steps by hand (RV9; test/gate/crops/asm.edn): the round trip, encode check, relax check, Go's testdata, the essential object verdict, then rv64i's check, its FP vectors, its Linux layer, the synthetic programs, the Go programs, the Go builds held to their pins
	bin/repr-asm corpus ensure && bin/repr-asm --arch riscv64 roundtrip && bin/repr-asm --arch riscv64 encode-check && bin/repr-asm --arch riscv64 relax-check && bin/repr-asm --arch riscv64 go-encode-check && bin/repr-asm --arch riscv64 object-verdict --only test/asm/essential-objverdict-riscv64.txt && bin/rv64i check && bin/rv64i fp-check --no-programs && bin/rv64i linux-check && bin/rv64i synth .tmp/rv64i/synth --run && bin/rv64i go-check && bin/rv64i go-check --tools gofmt && bin/rv64i go-check --tools --native-only && bin/rv64i goroot-check --build-only --verify
rv64i-light: ## rv64i, RISC-V's machine (RV7): its light driver built alone by TamaGo's go into .tmp/rv64i/rv64i (bin/rv64i light)
	bin/rv64i light
rv64i-run: ## a static riscv64 executable run on rv64i, its bytes decoded; FORMS=... runs an eval build's forms (bin/rv64i run [--forms FORMS] EXE [ARG...]; EXE=..., ARGS=...)
	bin/rv64i run $(if $(FORMS),--forms $(FORMS)) $(EXE) $(ARGS)
rv64i-check: ## test/asm/rv64i/'s programs on rv64i from their forms (eval) and bytes (AOT), each by its stated verdict, the forms against the decoded words, the controls, against test/asm/rv64i/known.edn and test/asm/rv64i-results-riscv64.edn (bin/rv64i check)
	bin/rv64i check
rv64i-record: ## rv64i's check recorded into test/asm/rv64i/known.edn and test/asm/rv64i-results-riscv64.edn (bin/rv64i check --record)
	bin/rv64i check --record
rv64i-decode-check: ## rv64i's generated decoder held to RV4's over every 16-bit word, RV64GC's records' words and seeded random words, with its control (bin/rv64i decode-check)
	bin/rv64i decode-check
rv64i-gen: ## rv64i's decode table go/arbace/rv64i/dectab.ae made from asm/riscv64/table.edn (bin/rv64i gen)
	bin/rv64i gen
rv64i-gen-check: ## rv64i's decode table made again and compared with the committed file (bin/rv64i gen-check)
	bin/rv64i gen-check
rv64i-linux-check: ## rv64i's Linux layer's numbers recomputed from musl 1.2.6's and Go's pinned sources, then its two Linux programs, with the controls (bin/rv64i linux-check)
	bin/rv64i linux-check
rv64i-synth: ## the 19 synthetic programs written into .tmp/rv64i/synth, proved, run on rv64i on both routes and relaxed and unrelaxed, against test/asm/rv64i-synth-results-riscv64.edn (bin/rv64i synth DIR --run)
	bin/rv64i synth .tmp/rv64i/synth --run
rv64i-synth-record: ## the synthetic programs' digests and runs recorded (bin/rv64i synth DIR --run --record)
	bin/rv64i synth .tmp/rv64i/synth --run --record
rv64i-fp-check: ## rv64i's F and D arithmetic over fpref's exact vectors, the generated FP programs current and run on both routes, with the controls (bin/rv64i fp-check; NOPROGRAMS=1: --no-programs)
	bin/rv64i fp-check $(if $(NOPROGRAMS),--no-programs)
rv64i-fp-record: ## rv64i's FP vectors' record test/asm/rv64i-fp/results.edn (bin/rv64i fp-check --record)
	bin/rv64i fp-check --record
rv64i-go-check: ## real Go programs (test/asm/rv64i-go/) built for linux/riscv64 by TamaGo's go and run on rv64i, judged by their own output (bin/rv64i go-check)
	bin/rv64i go-check
rv64i-go-tools: ## Go's tools built for linux/riscv64 and run on rv64i, each run byte for byte the amd64 builds' native run (bin/rv64i go-check --tools [TOOL...]; TOOLS=gofmt|vet|compile)
	bin/rv64i go-check --tools $(TOOLS)
rv64i-go-record: ## rv64i's Go programs' and tools' runs recorded into test/asm/rv64i-go-results-riscv64.edn (bin/rv64i go-check --record-results, go-check --tools --record-results)
	bin/rv64i go-check --record-results && bin/rv64i go-check --tools --record-results
rv64i-goroot-check: ## goi's $GOROOT/test corpus built for linux/riscv64 and run on rv64i, by each test's own standard, against test/asm/rv64i-goroot-results-riscv64.edn (bin/rv64i goroot-check; JOBS=...)
	bin/rv64i goroot-check --jobs $(or $(JOBS),4)
rv64i-goroot-record: ## rv64i's $GOROOT/test check recorded (bin/rv64i goroot-check --record)
	bin/rv64i goroot-check --record --jobs $(or $(JOBS),4)
a64i-arbace-check: ## Arbace's own linux/arm64 executable (stage 0) on a64i: -e '(+ 1 2)', a REPL session and a namespace load, each equal to this arm64 CPU's run byte for byte, its lockstep equal to the first thread (bin/a64i arbace-check; AR25)
	bin/a64i arbace-check
x86i-light: ## x86i, the x86-64 integer machine (AX5.2): its light driver built alone by TamaGo's go into .tmp/x86i/x86i (bin/repr-asm x86i light)
	bin/repr-asm x86i light
x86i-run: ## a static x86-64 executable run on x86i: its status, or 128 + the signal (bin/repr-asm x86i run EXE [ARG...]; EXE=..., ARGS=...)
	bin/repr-asm x86i run $(EXE) $(ARGS)
x86i-decode-text: ## an executable's code sections as x86i's decoder decodes them (bin/repr-asm x86i decode-text EXE; EXE=...)
	bin/repr-asm x86i decode-text $(EXE)
x86i-trace: ## the lockstep: EXE run natively under ptrace and on x86i, compared at each system call (MODE=sys), each instruction (MODE=step), or bisected to the first differing instruction (MODE=bisect) (bin/repr-asm x86i trace --mode MODE EXE; EXE=...)
	bin/repr-asm x86i trace --mode $(or $(MODE),sys) $(EXE)
x86i-gen: ## x86i's decode tables go/arbace/x86i/dectab.ae made from asm/amd64/table.edn (bin/repr-asm x86i gen)
	bin/repr-asm x86i gen
a64m-light: ## a64m, a64i with a kernel's side of the processor and a small machine: its light driver into .tmp/a64m/a64m (bin/repr-asm a64m light)
	bin/repr-asm a64m light
a64m-run: ## an arm64 kernel booted on a64m, its serial line on stdout, the same at every run (bin/repr-asm a64m run [OPTION...] IMAGE; IMAGE=..., OPTS=...)
	bin/repr-asm a64m run $(OPTS) $(IMAGE)
a64m-check: ## test/asm/a64m/'s small kernels on a64m, by their verdicts, with the controls (bin/repr-asm a64m-check)
	bin/repr-asm a64m-check
x86m-light: ## x86m, x86i with a kernel's side of the processor and a small machine: its light driver into .tmp/x86m/x86m (bin/repr-asm x86m light)
	bin/repr-asm x86m light
x86m-run: ## an ELF kernel booted on x86m, its serial line on stdout, the same at every run (bin/repr-asm x86m run [OPTION...] IMAGE; IMAGE=..., OPTS=...)
	bin/repr-asm x86m run $(OPTS) $(IMAGE)
x86m-check: ## test/asm/x86m/'s small kernels on x86m, by their verdicts and beside this host's processor under KVM, with the controls (bin/repr-asm x86m-check)
	bin/repr-asm x86m-check
x86i-gen-check: ## x86i's decode tables regenerated and compared with the committed file (bin/repr-asm x86i gen-check)
	bin/repr-asm x86i gen-check
x86i-synth: ## x86i's synthetic programs, one a family, written into .tmp/x86i/synth, their digests against test/asm/x86i/synth-digests.edn (bin/repr-asm x86i synth DIR)
	bin/repr-asm x86i synth .tmp/x86i/synth
x86i-check: ## test/asm/run/'s, x86i's own and the synthetic programs run on x86i, judged by their verdicts, the CPU's runs and the lockstep, decoded against arbace.asm.amd64.decode, with the coverage and the controls (bin/repr-asm x86i-check)
	bin/repr-asm x86i-check
x86i-record: ## x86i's check recorded into test/asm/x86i-results-amd64.edn (bin/repr-asm x86i-check --record)
	bin/repr-asm x86i-check --record
x86i-decode-check: ## x86i's Go decoder against arbace.asm.amd64.decode over MC/X86's met encodings and MC/Disassembler/X86's 64-bit strings (bin/repr-asm x86i-decode-check)
	bin/repr-asm x86i-decode-check
x86i-decode-record: ## x86i's decode check recorded into test/asm/x86i-decode-results-amd64.edn (bin/repr-asm x86i-decode-check --record)
	bin/repr-asm x86i-decode-check --record
repr-asm-divergences: ## repr/asm's recorded round trip judged against its classes (bin/repr-asm [--arch ARCH] divergences; ARCH=amd64|arm64)
	bin/repr-asm $(if $(ARCH),--arch $(ARCH)) divergences
repr-asm-table-arm64: ## A64's encoding tables regenerated: Go's arm64asm and cmd/internal/obj/arm64's, and LLVM's AArch64 records by Arbace's TableGen (bin/repr-asm --arch arm64 table gen)
	bin/repr-asm --arch arm64 table gen
repr-asm-table-check-arm64: ## the committed A64 tables equal to a fresh generation from TamaGo's GOROOT and llvm-project 23.1.5's AArch64 .td (bin/repr-asm --arch arm64 table check)
	bin/repr-asm --arch arm64 table check
repr-asm-table-oracle-arm64: ## the oracle tier's, by hand: the LLVM table's instructions, AsmStrings and encodings against the host's llvm-tblgen 23.1.5 (bin/repr-asm --arch arm64 table oracle)
	bin/repr-asm --arch arm64 table oracle
.PHONY: repr-asm-table-riscv64 repr-asm-table-check-riscv64 repr-asm-table-oracle-riscv64 repr-asm-encode-riscv64 repr-asm-relax-riscv64
.PHONY: repr-asm-objverdict-riscv64 repr-asm-objverdict-record-riscv64
repr-asm-objverdict-riscv64: ## RV5: MC/RISCV's object tests by their own CHECK lines over Arbace's objects and views, and RV3's object-level errors, against test/asm/objverdict-results-riscv64.edn (bin/repr-asm --arch riscv64 object-verdict)
	bin/repr-asm --arch riscv64 object-verdict
repr-asm-objverdict-record-riscv64: ## RV5's object verdict recorded into test/asm/objverdict-results-riscv64.edn (bin/repr-asm --arch riscv64 object-verdict --record)
	bin/repr-asm --arch riscv64 object-verdict --record
repr-asm-table-riscv64: ## RV2: the riscv64 table regenerated, LLVM's RISCV.td records by Arbace's TableGen (bin/repr-asm --arch riscv64 table gen)
	bin/repr-asm --arch riscv64 table gen
repr-asm-table-check-riscv64: ## the committed riscv64 table equal to a fresh generation from llvm-project 23.1.5's RISC-V .td (bin/repr-asm --arch riscv64 table check)
	bin/repr-asm --arch riscv64 table check
repr-asm-encode-riscv64: ## RV3: MC/RISCV's standard files, every stated encoding and error by arbace.repr.asm.riscv64.enc, against test/asm/encode-results-riscv64.edn (bin/repr-asm --arch riscv64 encode-check)
	bin/repr-asm --arch riscv64 encode-check
repr-asm-relax-riscv64: ## RV3: branch relaxation, the stated targets of MC/RISCV's relaxation tests against the layout's (bin/repr-asm --arch riscv64 relax-check)
	bin/repr-asm --arch riscv64 relax-check
.PHONY: repr-asm-lld-riscv64 repr-asm-lld-record-riscv64 repr-asm-lld-objects-riscv64
repr-asm-lld-riscv64: ## RV6: lld's riscv tests and P4 by their CHECK lines, Arbace's assembler, linker with relaxation and views, against test/asm/lld-results-riscv64.edn, its classes and controls (bin/repr-asm --arch riscv64 lld-check)
	bin/repr-asm --arch riscv64 lld-check
repr-asm-lld-record-riscv64: ## RV6's check recorded into test/asm/lld-results-riscv64.edn (bin/repr-asm --arch riscv64 lld-check --record)
	bin/repr-asm --arch riscv64 lld-check --record
repr-asm-lld-objects-riscv64: ## the oracle tier's, by hand: llvm-mc's objects and ld.lld's outputs of lld's riscv tests' RUN lines in DIR (bin/repr-asm --arch riscv64 lld-objects DIR; DIR=...)
	bin/repr-asm --arch riscv64 lld-objects $(DIR)
.PHONY: rv64i-torture-verify rv64i-torture-check rv64i-torture-run rv64i-torture-eval rv64i-torture-make rv64i-torture-native
rv64i-torture-verify: ## RV7: the torture packs' SHA-256 pins and manifests (bin/rv64i-torture verify)
	bin/rv64i-torture verify
rv64i-torture-check: ## RV7: the torture packs assembled and linked by Arbace's own tools into static ELFs, against test/asm/rv64i/torture-aot-results.edn, its classes and controls (bin/rv64i-torture check; 40 minutes)
	bin/rv64i-torture check
rv64i-torture-run: ## RV7: the packs' ELFs run on rv64i, exit 0 the verdict, against test/asm/rv64i/torture-run-results.edn (bin/rv64i-torture run; 2 minutes)
	bin/rv64i-torture run
rv64i-torture-native: ## the oracle tier's, by hand: the run record's failures built for x86-64 by the host's clang 23 and gcc and run natively, against test/asm/rv64i/torture-native-results.edn: the triage's evidence (bin/rv64i-torture native)
	bin/rv64i-torture native
rv64i-torture-eval: ## RVS48 (b): a sample of the packs (test/asm/rv64i/torture-eval-sample.txt) on rv64i's eval route over relaxed and --no-relax links, held to the AOT route (bin/rv64i-torture eval)
	bin/rv64i-torture eval
rv64i-torture-make: ## the oracle tier's, by hand: clang 23 and gcc 16.2 compile gcc's torture programs, musl and compiler-rt's builtins to the packs (bin/rv64i-torture make)
	bin/rv64i-torture make
repr-asm-table-oracle-riscv64: ## the oracle tier's, by hand: the riscv64 table's instructions, pseudo-instructions, aliases, compress patterns, extensions, ... against the host's llvm-tblgen (bin/repr-asm --arch riscv64 table oracle)
	bin/repr-asm --arch riscv64 table oracle
.PHONY: repr-asm-decode-riscv64 repr-asm-decode-record-riscv64 repr-asm-decode-cross-riscv64
repr-asm-decode-cross-riscv64: ## RV4's cross-check: decode-check's cases decoded by Arbace and by Go's riscv64asm (the rvgo driver), agreement by class against test/asm/decode-cross-riscv64.edn (bin/repr-asm --arch riscv64 decode-cross)
	bin/repr-asm --arch riscv64 decode-cross
repr-asm-decode-riscv64: ## RV4: riscv64's decoder and canonical printer, Disassembler/RISCV's CHECK lines and MC/RISCV's stated encodings, against test/asm/decode-results-riscv64.edn (bin/repr-asm --arch riscv64 decode-check [dis|enc]; LEVELS=...)
	bin/repr-asm --arch riscv64 decode-check $(LEVELS)
repr-asm-decode-record-riscv64: ## RV4's decode check recorded into test/asm/decode-results-riscv64.edn (bin/repr-asm --arch riscv64 decode-check --record)
	bin/repr-asm --arch riscv64 decode-check --record $(LEVELS)
repr-asm-encode-check-arm64: ## AR2's encode check: MC/AArch64's stated encodings, CHECK texts and error lines against test/asm/encode-results-arm64.edn, its classes and controls (bin/repr-asm --arch arm64 encode-check [CORPUS...]; CORPORA=...)
	bin/repr-asm --arch arm64 encode-check $(CORPORA)
repr-asm-encode-record-arm64: ## AR2's encode check recorded into test/asm/encode-results-arm64.edn (bin/repr-asm --arch arm64 encode-check --record)
	bin/repr-asm --arch arm64 encode-check --record $(CORPORA)
repr-asm-object-roundtrip-arm64: ## judge-rest: arm64's objects judged by their own sources' round trip, each linked alone and its words decoded by a64i against the source's forms at the same layout, with the controls of test/asm/controls-object-roundtrip-arm64.txt (bin/repr-asm --arch arm64 object-roundtrip [CORPUS|CORPUS/NAME...]; CORPORA=..., default a64-musl a64-synthetic)
	bin/repr-asm --arch arm64 object-roundtrip $(CORPORA)
repr-llvm-check: ## repr/llvm's check families against their records, the tests' own verdicts where they have one, no LLVM tool (bin/repr-llvm check FAMILY; FAMILY=roundtrip-llvmtest|text-llvmtest|verify-llvmtest|verify-probes|roundtrip-rt|text-rt|verify-rt|verify-rt-heldout)
	bin/repr-llvm check $(FAMILY)
repr-llvm-check-essential: ## repr/llvm's essential subsets of the four families (the gate's llvm-read-essential, llvm-print-essential)
	bin/repr-llvm check roundtrip-llvmtest --essential && bin/repr-llvm check verify-llvmtest --essential && bin/repr-llvm check verify-probes --essential && bin/repr-llvm check text-llvmtest --essential
repr-llvm-probes-check: ## the probes' reviewed `; verdict:` and `; rule:` lines held to their form, nothing run (bin/repr-llvm probes-check)
	bin/repr-llvm probes-check
repr-llvm-probes-oracle: ## the oracle tier: the probes' stated verdicts against opt's record, each flipped a control (bin/repr-llvm probes-oracle)
	bin/repr-llvm probes-oracle
repr-llvm-reviewed-check: ## llvm/test's reviewed verify verdicts (test/llvm/llvmtest-reviewed.tsv) checked against their RUN lines (bin/repr-llvm reviewed-check)
	bin/repr-llvm reviewed-check
repr-llvm-judge-out-check: ## the cases out of the judge's cases (test/llvm/judge-out.tsv) held to the checks' own verdicts (bin/repr-llvm judge-out-check)
	bin/repr-llvm judge-out-check
llvm-controls-test: ## the LLVM row's negative controls wired: a control crossing a module with itself fails each check (test/repr/llvm/controls-test.bash)
	test/repr/llvm/controls-test.bash
repr-llvm-record-opt: ## opt -passes=verify's verdicts of IR lists recorded into test/llvm/ref-opt23.edn, verify-check's reference without opt (bin/repr-llvm record-opt LIST...; LISTS=...)
	bin/repr-llvm record-opt $(LISTS)
repr-llvm-record-rt: ## the round trip's judges (clang -c's objects, llvm-as's bitcode) recorded into test/llvm/ref-rt23.edn, roundtrip's reference without clang (bin/repr-llvm record-rt LIST WORK; LIST=... WORK=...)
	bin/repr-llvm record-rt $(LIST) $(WORK)
llvmi-ir-make: ## llvmi's pinned IR made afresh by clang 23 (test/llvm/ir/{tx,c}.tar.xz, their pins, manifests, commands; bin/llvmi ir-make)
	bin/llvmi ir-make
llvmi-ir-make-rt: ## the pack rt (LLS31 (a)): test/llvm/rt-builds.tsv's modules by clang, clang++, rustc and llvm-stress with Arbace's mutants (test/llvm/ir/rt.tar.xz; bin/llvmi ir-make rt)
	bin/llvmi ir-make rt
repr-llvm-records-verify: ## the oracle tier: every 25th entry of opt's and the round trip's records recorded again by the host's LLVM and compared (bin/repr-llvm records-verify)
	bin/repr-llvm records-verify --sample 25
llvmi-run: ## llvmi: an IR module lowered to C and run by ci (bin/llvmi run FILE; FILE=...)
	bin/llvmi run $(FILE)
llvmi-check: ## llvmi's eval check: llvm/test's ExecutionEngine modules, C's synth and run programs, gcc's torture sample and C++'s samples as clang 23's pinned IR (test/llvm/ir), lowered and run by ci judged by the tests' own verdicts (lit's, gcc's torture harness's), else against lli 23's recorded runs; no clang or lli (bin/llvmi check)
	bin/llvmi check
llvmi-check-essential: ## llvmi's essential subset, test/llvm/essential-check.txt's ten modules with the negative controls (bin/llvmi check --essential)
	bin/llvmi check --essential
llvmi-check-aot: ## llvmi's AOT check: the same lowered C through cf2g and TamaGo's go (bin/llvmi check --aot)
	bin/llvmi check --aot
llvmi-record-ref: ## lli 23's runs of llvmi's modules recorded into test/llvm/ref-lli23.edn (bin/llvmi record-ref)
	bin/llvmi record-ref
llvmi-divergences: ## llvmi's recorded eval check judged against test/llvm/divergences-eval.edn (bin/llvmi divergences)
	bin/llvmi divergences
llvmi-derived-check: ## llvmi's reviewed outcomes (test/llvm/selfref-derived.edn) judged against the recorded runs, with controls; nothing run (bin/llvmi derived-check)
	bin/llvmi derived-check
cppi-codegen-check: ## C++ without clang (doc/cpp/CODEGEN.md): test/cpp/codegen's samples by the native parser, arbace.cpp.sema and arbace.cpp.codegen, lowered and run against clang's IR lowered and run (bin/cppi codegen-check WORK; WORK=..., default .tmp/cppi/codegen)
	bin/cppi codegen-check $(or $(WORK),.tmp/cppi/codegen)
cppi-codegen-gen: ## CP302 (a): the code generator's light half, the gate's cpp-codegen-gen: test/cpp/codegen's samples generated without clang, the refusals and the forms' digests against test/cpp/codegen/refusals.edn and forms.sha256 (bin/cppi codegen-gen)
	bin/cppi codegen-gen
cppi-runtime-build: ## C++'s lowered runtime: libsupc++ and libstdc++-v3/src compiled to IR by the oracle (pinned by test/cpp/runtime/ir.sha256), lowered and archived into .tmp/cppi/runtime (bin/cppi runtime-build)
	bin/cppi runtime-build
cppi-selftest: ## the C++ checks' own tests: each check put in a situation review 007 found mishandled (bin/cppi selftest [NAME...]; test/cpp/selftest/)
	bin/cppi selftest
cppi-testsuite: ## libstdc++'s testsuite extracted from the pinned gcc tarball into .tmp/cppi/gcc (bin/cppi testsuite)
	bin/cppi testsuite
repr-c-host-record: ## record the reference's answers repr/c's preprocessor reads with under test/c/host/: gcc 15.2's predefined macros per standard, search list, __has_* answers, the headers' digests (bin/repr-c host record)
	bin/repr-c host record
repr-c-host-check: ## the host's gcc still gives test/c/host/'s answers and its headers their digests (bin/repr-c host check)
	bin/repr-c host check
repr-c-ccdump: ## build the oracle tools/ccdump against go-whim's cc at its pin into .tmp/repr-c/ccdump/ (bin/repr-c ccdump-build)
	bin/repr-c ccdump-build
repr-c-check: ## repr/c's token check: every corpus file read in place lexed and preprocessed by the port and by cc, equal or known, and judged by gcc -E's recorded digest (bin/repr-c check --tokens)
	bin/repr-c check --tokens
repr-c-record: ## gcc -E on every corpus file, its digests (test/repr/c/pp-gcc.sha256) and the token check's known file rewritten (bin/repr-c check --tokens --record)
	bin/repr-c check --tokens --record
repr-c-gcc-tests: ## gcc 15.2's tarball checked against its pin and its testsuite extracted into .tmp/repr-c/ (bin/repr-c gcc-tests)
	bin/repr-c gcc-tests
repr-c-parse-check: ## repr/c's tree check: every corpus file and 7,700 mutants parsed by the port and by cc, the trees equal node for node or known (bin/repr-c parse-check)
	bin/repr-c parse-check
repr-c-read: ## a C file's C forms, FILE=... (its .ae on the standard output; bin/repr-c read FILE)
	bin/repr-c read $(FILE)
repr-c-print: ## a C forms unit's C text, FILE=....ae (mode :lines, or the original for a unit read --full; bin/repr-c print FILE)
	bin/repr-c print $(FILE)
repr-c-roundtrip: ## repr/c's round trip: every corpus file read into C forms, printed and read again, :full byte for byte, the print's objects the original's and its runs too (bin/repr-c roundtrip)
	bin/repr-c roundtrip
repr-c-corpus-dedup: ## the C corpora collapsed by :dedup (torture-execute-mirror: its files not byte-identical to torture-execute's) recomputed and checked against test/c/corpora.edn's :files (bin/repr-c corpus-dedup --check)
	bin/repr-c corpus-dedup --check
repr-c-record-gcc: ## gcc -fsyntax-only's acceptance of every corpus file recorded (test/repr/c/parse-gcc.tsv, CS61 (a)), then the round trip (bin/repr-c roundtrip --record-gcc)
	bin/repr-c roundtrip --record-gcc
ci-diagnose: ## a C file read by repr/c and checked by ci's checker: the errors it gives, those gcc 15.2 gives, FILE=... (bin/ci diagnose FILE)
	bin/ci diagnose $(FILE)
ci-run: ## a C program read, checked, linked with musl 1.2.6's forms and run by ci, FILE=... (bin/ci run FILE)
	bin/ci run $(FILE)
ci-check: ## ci's check: every program of the C run corpora run by ci against gcc 15.2's recorded run, every non-pass classed (bin/ci check)
	bin/ci check
ci-check-aot: ## ci's AOT check: every program of the C run corpora translated by cf2g into Go, built in shards and run against gcc 15.2's run and the interpreted run (bin/ci check --aot)
	bin/ci check --aot
ci-check-essential: ## the essential subset of ci's run-level check (test/c/essential-check.txt: two passes of each corpus and one of each class), judged against the record (bin/ci check --only)
	bin/ci check --only test/c/essential-check.txt
ci-aot-essential: ## the essential subset of ci's AOT check (test/c/essential-aot.txt: six passes, a refused program, the threads class), judged against the record (bin/ci check --aot --only)
	bin/ci check --aot --only test/c/essential-aot.txt
ci-dg: ## the C23 corpus by its dg directives: gcc 15.2's c23 tests, the checker's errors judged by line and kind (bin/ci dg)
	bin/ci dg
ci-dg-essential: ## the essential subset of the C23 dg check: one file of each diagnostic family, all must pass (bin/ci dg --essential)
	bin/ci dg --essential
ci-aot-translate: ## a C program's node program translated by cf2g into Go forms printed as OUT/prog.go, NODES=... OUT=... (bin/ci aot NODES OUT)
	bin/ci aot $(NODES) $(OUT)
ci-repl-session: ## ci's REPL session (test/c/repl/letters.ae: a unit typed at the REPL, run, redefined, run again) against its output (bin/ci repl-session)
	bin/ci repl-session
ci-judge-test: ## the judges' unit tests of ci: the dg verdict, the run level's result and record comparison (bin/ci judge-test)
	bin/ci judge-test
ci-c2j-check: ## ci's and repr/c's namespaces compiled by c2j alone, as the re-seed's build compiles them (the essential step c-c2j; bin/ci c2j-check)
	bin/ci c2j-check
ci-cinterp-check: ## CInterp's Go side (go/arbace/cinterp, ci, crt) built with a stand-in jrt and run on test/c/cinterp/'s fixtures against cirun, EXE=... an executable built with ci instead (bin/ci cinterp-check [--exe EXE])
	bin/ci cinterp-check $(if $(EXE),--exe $(EXE))
ci-divergences: ## ci's recorded check judged against its classes, test/c/divergences.edn (bin/ci divergences)
	bin/ci divergences
ci-musl-lock-test: ## the musl forms cache's index and lock test, by hand (test/c/musl-lock-test.bash; the weekly step c-musl-lock)
	test/c/musl-lock-test.bash
ci-musl: ## musl 1.2.6 prepared and read into C forms for ci's libc, .tmp/ci-musl/ (bin/ci musl prepare, bin/ci musl read)
	bin/ci musl prepare && bin/ci musl read
ci-runtime: ## ci's prebuilt runtime: every musl unit checked and built once into its cached fragment, .tmp/ci-runtime/, the other keys' removed (bin/ci runtime build)
	bin/ci runtime build
ci-aot-lib: ## RES34: every musl unit translated once by cf2g into its cached Go package, .tmp/ci-aot-lib/, which check --aot links (bin/ci aot-lib build)
	bin/ci aot-lib build
ci-cirun-build: ## ci's back end (go/arbace/crt, go/arbace/ci) printed and built with tools/cirun, the light path's runner (bin/ci cirun-build)
	bin/ci cirun-build
ci-annot: ## a C file's annotations by ci's checker (types, values, layouts, linkage; tools/ccdump's types format), FILE=... (bin/ci annot FILE)
	bin/ci annot $(FILE)
ci-annotations: ## the checker's check: every corpus file checked, its annotations equal to cc's checker's or classed, no error where gcc accepts (bin/ci annotations)
	bin/ci annotations
ci-annotations-record: ## the checker's check, test/repr/c/annot-known.edn rewritten from the files that do not pass (bin/ci annotations --record)
	bin/ci annotations --record
ci-record-ref: ## gcc 15.2's runs of the single-file C run corpora recorded as data, test/c/ref-gcc15.edn: -O0 the judge, -O2 the witness (bin/ci record-ref)
	bin/ci record-ref
ci-synth: ## synth-c23's C23 programs written into test/c/synth/ from its table, test/c/synth/table.edn (bin/ci synth)
	bin/ci synth
ci-synth-check: ## synth-c23's committed programs and its corpus count against its table (bin/ci synth --check)
	bin/ci synth --check
repr-c-c23: ## C23's conformance judges over test/c/c23/ and their control (bin/repr-c check --c23)
	bin/repr-c check --c23
goi-annotations: ## goi's checker over tamago/goroot, linux std, GOROOT/test: no error, every annotation verified (bin/goi annotations)
	bin/goi annotations
goi-test: ## goi's tests: the checker's (invalid forms with gc's messages, checked trees), the interpreter's programs against gc, Go forms at the REPL (bin/goi test --gc; after `make build`)
	bin/goi test --gc
goi-check: ## goi's check: GOROOT/test's run programs interpreted against gc, its errorcheck programs' errors judged as Go's test driver does (gc's syntax errors, the raw forms of invalid programs: GP6; gc's branch checks, noder's pragmas and declaration checks: GPS41 (c)), against test/goi/check-linux-amd64.edn (bin/goi check; after `make build`)
	bin/goi check
goi-check-aot: ## Go's AOT level: goi's corpora built by arbace.build.go and run, errorcheck programs printed from mode :full and compiled by gc, against gc on the originals; test/goi/check-aot-linux-amd64.edn (bin/goi check --aot --jobs 8)
	bin/goi check --aot --jobs 8
goi-check-aot-essential: ## its essential subset, as bin/gate runs it: test/goi/essential-aot.txt's programs (bin/goi check --aot --essential --jobs 8)
	bin/goi check --aot --essential --jobs 8
goi-check-nethttp: ## the net/http corpus (NH1): test/nethttp's 66 loopback programs at the gc level and interpreted by goi against gc's runs, test/nethttp/check-linux-amd64.edn, the non-passes in test/nethttp/divergences.edn (bin/goi check --corpus nethttp)
	bin/goi check --corpus nethttp
goi-check-nethttp-arbace: ## NH12 (a)'s set: test/nethttp/arbace's Arbace programs (fns as handlers and RoundTrippers, reify, a handler at the REPL, the refused import) against their hand-written outputs (bin/goi check --corpus nethttp --arbace)
	bin/goi check --corpus nethttp --arbace
goi-divergences: ## v1's divergences: every program of goi's check not passing in a class of test/goi/divergences.edn, by design or deferred (bin/goi divergences; bin/goi check runs it)
	bin/goi divergences
java-check: ## Java's conformance check: jdk26u's jtreg run tests read by repr/java and interpreted (file by file), against the JDK's recorded runs (test/java/ref-jdk26.edn), every test not passing in a class of test/java/divergences.edn (bin/java-check; after `make build-java`)
	bin/java-check
java-check-compiled: ## its compiled level: the tests translated by j2g in shards of programs and run (bin/java-check --levels compiled; after `make build`, which leaves the compiled namespaces)
	bin/java-check --levels compiled
java-check-analyze: ## JCS265 (b): the compiled level's j2g analysis alone, light (2 GiB, no translation): each test refused (j2g's reason) or analyzed, saved in .tmp/java-check-analyze, never judged; LIST=FILE of test ids (bin/java-check --levels read,compiled --analyze-only --shard-size 30)
	bin/java-check --levels read,compiled --analyze-only --shard-size 30 --jobs 2 --save .tmp/java-check-analyze $(if $(LIST),--list $(LIST))
java-check-compiled-essential: ## its essential subset, as bin/gate runs it: the essential tests that pass compiled, in one program cached by key (bin/java-check --essential-compiled)
	bin/java-check --essential-compiled
java-check-print: ## its print level: every read test's forms printed back to Java by repr/java's printer, javac on Arbace accepting it, read again to the same forms, its class files against the original's, mode :full printed back byte for byte (bin/java-check --levels print; after `make build-java`)
	bin/java-check --levels print
java-check-nread: ## its nread level: every run test read without javac (the native parser and provider, a file that meets what only javac answers read by javac, counted by reason), the forms against javac's read (bin/java-check --levels read,nread; after `make build-java`)
	bin/java-check --levels read,nread
java-check-judge: ## its judgment of saved runs alone (seconds): RESULTS=... (bin/java-check --save's results.tsv files) against the classes and records (bin/java-check --judge, as bin/gate's java-judge)
	bin/java-check --judge $(RESULTS)
java-check-rejudge: ## JCV1: the whole corpus judged again by the tests' own verdicts from the gate's newest saved results alone (bin/java-check --judge --latest-saved)
	bin/java-check --judge --latest-saved
java-check-oracle: ## JCV1: the oracle tier, by hand at a tag: the same saved results judged by the JDK's recorded runs against test/java/oracle/ (bin/java-check --judge --oracle --latest-saved)
	bin/java-check --judge --oracle --latest-saved
java-check-stale: ## D356-2 (a): a level's record against today's world, no run (seconds): the rows neither passing nor by design whose reason cites a class or member the world now holds, by name, with the controls; LEVEL=compiled|interp|..., ARGS=--ids (bin/java-check --stale-reasons LEVEL)
	bin/java-check --stale-reasons $(or $(LEVEL),compiled) $(ARGS)
java-golden: ## JCV2, JCS361 (a): the golden files (test/java/jls/NAME.out, test/java/golden/ID.out) against their reviews, line by line (test/java/jls/golden.edn, test/java/golden/AREA.edn; bin/java-check golden; ARGS=--oracle: each against the JDK's recorded stdout too; --control: each jtreg golden file with a byte changed must fail)
	bin/java-check golden $(ARGS)
java-verdicts: ## JCV1: whose verdict judges each test (its own, jtreg's, or the JDK's recorded stdout), test/java/verdicts.edn checked against the sources (bin/java-check verdicts --verify)
	bin/java-check verdicts --verify
java-check-essential: ## its essential subset: test/java/essential.txt's tests interpreted from their committed forms (bin/java-check --essential, as bin/gate)
	bin/java-check --essential
java-forms-verify: ## the essential tests' committed forms (test/java/forms/) read afresh on javac's tool executable, byte for byte (bin/java-check --forms verify; --full's)
	bin/java-check --forms verify
java-forms-update: ## the essential tests' forms written again, with their provenance (bin/java-check --forms update; after a change to repr/java)
	bin/java-check --forms update
java-check-diagnostics: ## its diagnostics level: langtools' golden-diagnostics tests compiled by javac on Arbace in place, the output against the golden files as jtreg compares them (bin/java-check --levels diagnostics; after `make build-java`)
	bin/java-check --levels diagnostics
java-check-ref: ## Java's conformance check's reference recorded afresh with the JDK: jtreg's tags scanned, the source sets, the JDK's javac and two runs (bin/java-check --record-ref)
	bin/java-check --record-ref
goi-divergences-aot: ## the AOT level's divergences: every program not passing in a class of test/goi/divergences-aot.edn (bin/goi divergences --aot)
	bin/goi divergences --aot

## repr/ocaml, OCaml's bridge (doc/ocaml/SPEC.md; O1: the spec, the helper and the pins)
repr-ocaml-ocdump: ## build the helper tools/ocdump into .tmp/ocdump/ with the host's ocamlopt on compiler-libs (bin/repr-ocaml ocdump-build)
	bin/repr-ocaml ocdump-build
repr-ocaml-spec-check: ## doc/ocaml/SPEC.md: every forms block reads, every example equals ocdump's output, every Parsetree constructor is in the checklist (bin/repr-ocaml spec-check)
	bin/repr-ocaml spec-check
repr-ocaml-samples: ## test/ocaml/samples/ read by ocdump and by Arbace's reader; the typed ones typed and lowered to Lambda (bin/repr-ocaml samples)
	bin/repr-ocaml samples
repr-ocaml-corpus: ## the corpora's counts and pins of test/ocaml/corpora.edn hold: OCaml 5.5.0's tarball (fetched once), go-whim's whiml (bin/repr-ocaml corpus check; --host: the host's compiler too)
	bin/repr-ocaml corpus check
repr-ocaml-corpus-count: ## the files and lines of every OCaml corpus (bin/repr-ocaml corpus count)
	bin/repr-ocaml corpus count
repr-ocaml-roundtrip: ## O2: OCaml -> forms -> OCaml over the stdlib, the compiler's sources and the samples: the helper's trees equal after the print, the print stable (bin/repr-ocaml roundtrip)
	bin/repr-ocaml roundtrip
repr-ocaml-roundtrip-all: ## the same over every corpus, go-whim's whiml and the testsuite too (bin/repr-ocaml roundtrip stdlib compiler-sources compiler-backend whiml testsuite samples)
	bin/repr-ocaml roundtrip stdlib compiler-sources compiler-backend whiml testsuite samples
repr-ocaml-text: ## O3: mode :full over the default corpora: the text printed from the forms equals the original byte for byte (bin/repr-ocaml roundtrip --text)
	bin/repr-ocaml roundtrip --text
repr-ocaml-cmi: ## O3: and the .cmi level: ocamlc -c on the original and on the print, the .cmi bytes equal; the :lines print's with -no-keep-locs too (bin/repr-ocaml roundtrip --cmi-lines)
	bin/repr-ocaml roundtrip --cmi-lines
repr-ocaml-types: ## OC183 (a): the typed signature level, the typer's signatures of the original and of the print equal, no ocamlc (bin/repr-ocaml roundtrip --text --types samples stdlib)
	bin/repr-ocaml roundtrip --text --types samples stdlib
oi-judges-fixtures: ## OC181 (a): the judges' own tests on fixtures, no toolchain (bin/oi judges-test --fixtures; --oracle the toolchain's parts)
	bin/oi judges-test --fixtures
repr-ocaml-dumps: ## O4: the typed and Lambda dumps of every file ocamlc compiles alone, read by Arbace's reader and shaped by SPEC 11.2, stable across two runs; sizes and seconds (bin/repr-ocaml dumps)
	bin/repr-ocaml dumps
repr-ocaml-native-check: ## the native reader (lexer.mll and parser.mly in Arbace) against the helper over the samples and the stdlib: dumps with positions and :full layouts equal byte for byte (bin/repr-ocaml native-check --layout)
	bin/repr-ocaml native-check --layout
repr-ocaml-menhir: ## the native parser's LALR(1) tables built from parser.mly equal to Menhir's own (boot/menhir/parser.ml) and to the committed arbace/repr/ocaml/tables.ae (bin/repr-ocaml menhir --check, --verify)
	bin/repr-ocaml menhir --check
repr-ocaml-ocamllex-check: ## OC186 (a): the native ocamllex over every .mll of the corpora and test/ocaml/ocamllex/, the outputs against the host's recorded ones (bin/repr-ocaml ocamllex-check; --host live)
	bin/repr-ocaml ocamllex-check
	bin/repr-ocaml menhir --verify
repr-ocaml-ocamlyacc-check: ## OC194 (a): the native ocamlyacc over the tarball's ocamlyacc grammars and test/ocaml/ocamlyacc/, each plain and -v, the outputs and messages against the host's recorded ones (bin/repr-ocaml ocamlyacc-check; --host live)
	bin/repr-ocaml ocamlyacc-check
oi-stdlib: ## O5: the stdlib built by ocamlc in dependency order and its Lambda dumped for oi, into .tmp/oi/lib/ (bin/oi stdlib)
	bin/oi stdlib
oi-build: ## O5: oi's light driver, go/arbace/oi's forms printed by repr/go and built by TamaGo's go (bin/oi build)
	bin/oi build
oi-table-check: ## OC170: oi listed in goi's table, checked by goi's checker in the four configurations and tabled, on stage 0 (bin/oi table-check)
	bin/oi table-check
oi-typer-check: ## oi's native front end (doc/ocaml/TYPER.md): test/ocaml/typer/'s samples typed and translated to Lambda by Arbace, against the committed oracle's signatures, raw and simplified Lambda, then run on oi against the toplevel's outputs (bin/oi typer-check)
	bin/oi typer-check

oi-stdlib-check: ## the stdlib's units typed natively (doc/ocaml/TYPER.md, T8) against bin/oi stdlib's Lambda, the typer's samples run on oi with the equal units native (bin/oi stdlib-check)
	bin/oi stdlib-check

oi-check: ## the testsuite's run programs typed by Arbace's typer (TY24 (a): the default) and run on oi, each judged by its own verdict (the .reference, the exit status) or ocamlc's recorded run, every non-pass classed (bin/oi check)
	bin/oi check
oi-check-ocdump: ## O5: the oracle's path, the programs' Lambda dumped by ocdump on the host's compiler-libs (bin/oi check --ocdump)
	bin/oi check --ocdump
oi-own-verdicts: ## the judged corpora's split, by the tests' own verdicts and by the recorded runs, the two against each other from the records (bin/oi own-verdicts --check)
	bin/oi own-verdicts --check
oi-check-native: ## T11 (doc/ocaml/TYPER.md): the run programs typed and translated by Arbace's typer and run on oi, against ocamlc's runs (test/ocaml/check-oi-native.edn) and compared with ocamlc's path (bin/oi check --native)
	bin/oi check --native
oi-typer-probe: ## T11: the run corpus's signatures and Lambda from Arbace's typer against the oracle's (bin/oi typer-probe)
	bin/oi typer-probe
oi-repl-check-native: ## T11: the recorded toplevel session with each phrase typed by Arbace's typer, against the ocaml toplevel's (bin/oi repl-check --native)
	bin/oi repl-check --native
oi-divergences: ## O5: oi's recorded results against test/ocaml/divergences.edn's classes (bin/oi divergences)
	bin/oi divergences
oi-reap-switch: ## OC185 (a): the native records' passes against their oracle twins', the REAP cells' switch when none has fewer (bin/oi reap-switch; --apply)
	bin/oi reap-switch
oi-record-ref: ## O5: ocamlc's and ocamlopt's runs of oi's run corpus recorded into test/ocaml/ref-ocaml55.edn (bin/oi record-ref)
	bin/oi record-ref
oi-repl: ## O5: the toplevel on oi: phrases typed and lowered by the oracle, values printed with their types (bin/oi repl)
	bin/oi repl
oi-aot-lib: ## O6: the stdlib's Lambda translated by o2j into Java forms over the runtime jdk/ocaml/, into .tmp/o6/lib/ (bin/oi aot-lib)
	bin/oi aot-lib
oi-check-aot: ## O6: the run programs translated by o2j and run at the light level (the Java forms interpreted), against ocamlopt's runs and oi's (bin/oi check --aot)
	bin/oi check --aot
oi-check-compiled: ## OT9's first fix: the run programs at the compiled level (o2j's packages, j2g over the JDK's forms, bin/build-go, in shards), against ocamlopt's runs and oi's: test/ocaml/check-aot-compiled.edn (bin/oi check --aot --level compiled); heavy: a night window
	bin/oi check --aot --level compiled
oi-divergences-aot: ## O6: the AOT level's recorded results against test/ocaml/divergences-aot.edn's classes (bin/oi divergences --aot)
	bin/oi divergences --aot
oi-suite-record-ref: ## O7: ocamlc's and ocamlopt's runs of the suite corpus (the testsuite's run tests O5 does not hold, the opam set's programs) into test/ocaml/ref-suite.edn (bin/oi suite record-ref)
	bin/oi suite record-ref
oi-suite-check: ## O7: the suite corpus on oi against ocamlc's runs, every non-pass classed (bin/oi suite check)
	bin/oi suite check
oi-suite-check-aot: ## O7: the suite corpus at the light AOT level against ocamlopt's runs and oi's (bin/oi suite check --aot)
	bin/oi suite check --aot
oi-suite-divergences: ## O7: the suite corpus' recorded results against test/ocaml/divergences-suite{,-aot}.edn (bin/oi suite divergences; --aot)
	bin/oi suite divergences
	bin/oi suite divergences --aot
oi-suite-expect: ## O7: the testsuite's expect tests on the host's expect tool (testsuite/tools/expect.ml on compiler-libs) into test/ocaml/ref-expect.edn (bin/oi suite expect)
	bin/oi suite expect
oi-suite-rollup: ## O7: every .ml and .mli of testsuite/ in a result or a class, from the levels' records, no runs (bin/oi suite rollup)
	bin/oi suite rollup
repr-ocaml-opam: ## O7: the opam set (fetched at pinned versions): read, round trip and :full text, dumps (bin/repr-ocaml roundtrip --text, dumps over the :opam-* corpora)
	bin/repr-ocaml roundtrip --text opam-sexplib0 opam-fmt opam-astring opam-uutf opam-re opam-yojson opam-containers opam-pprint opam-cmdliner opam-base64
	bin/repr-ocaml dumps opam-sexplib0 opam-fmt opam-astring opam-uutf opam-re opam-yojson opam-containers opam-pprint opam-cmdliner opam-base64
repr-python-fetch: ## PY1: CPython 3.14.10's tarball and the site-packages apks fetched once into .tmp/repr-python/, checked by their pins, extracted (bin/repr-python pins --fetch)
	bin/repr-python pins --fetch
repr-python-pins: ## PY1: the oracle (CPython 3.14.10 at its pin), the tarball, the apks and every corpus's measures of test/python/corpora.edn hold (bin/repr-python pins --check --oracle; without --oracle the files alone)
	bin/repr-python pins --check --oracle
repr-python-count: ## PY1: every Python corpus's files, lines, digest, test methods and rejected files as measured now (bin/repr-python pins --count)
	bin/repr-python pins --count
repr-python-spec-check: ## PY1: doc/python/SPEC.md's checklist against Parser/Python.asdl and the oracle's ast, its examples, its forms blocks read (bin/repr-python spec-check)
	bin/repr-python spec-check
repr-python-samples: ## PY1: test/python/samples/ parsed and compiled by the oracle, every ast node class covered (bin/repr-python samples)
	bin/repr-python samples
repr-python-roundtrip: ## PY2: Python -> forms -> Python over samples, stdlib, site-packages and Lib/test, levels forms, ast and code, against test/python/roundtrip-known.edn (bin/repr-python roundtrip; CORPUS=a b)
	bin/repr-python roundtrip $(CORPUS)
repr-python-record: ## PY2: the round trip with its known file and costs rewritten; a file of no class exits 3 (bin/repr-python roundtrip --record; CORPUS=a b)
	REPR_PYTHON_ORACLE=live bin/repr-python roundtrip --record $(CORPUS)
repr-python-check: ## PY2, PY3: spec-check, the samples and both round trips (:lines, :full) over the default corpora (bin/repr-python check)
	bin/repr-python check
repr-python-text: ## PY3: mode :full woven and printed back byte for byte, levels text and marshal, against test/python/full-known.edn (bin/repr-python roundtrip --text; CORPUS=a b)
	bin/repr-python roundtrip --text $(CORPUS)
repr-python-text-record: ## PY3: the :full round trip with its known file and costs rewritten; a file of no class exits 3 (bin/repr-python roundtrip --text --record; CORPUS=a b)
	REPR_PYTHON_ORACLE=live bin/repr-python roundtrip --text --record $(CORPUS)
repr-python-lex-check: ## PY9a: the native lexer against CPython's tokenizer, both streams and their errors, over the corpora and 2,000 files' mutants, against test/python/lex-check-known.edn (bin/repr-python lex-check; CORPUS=a b)
	bin/repr-python lex-check $(CORPUS)
repr-python-lex-record: ## PY9a: the token check with its known file rewritten; a file of no class exits 3 (bin/repr-python lex-check --record; CORPUS=a b)
	bin/repr-python lex-check --record $(CORPUS)
repr-python-pegen: ## PY9b: arbace/repr/python/parser.ae generated from CPython 3.14.10's Grammar/python.gram by pegen ported to Arbace (bin/repr-python pegen)
	bin/repr-python pegen
repr-python-pegen-check: ## PY9b: the parser generated again equal to the committed arbace/repr/python/parser.ae (bin/repr-python pegen --check)
	bin/repr-python pegen --check
repr-python-parse-check: ## PY9b: the native reader against ast.parse (the helper's dumps byte for byte), the corpora and mutants, against test/python/parse-check-known.edn (bin/repr-python parse-check; CORPUS=a b)
	bin/repr-python parse-check $(CORPUS)
repr-python-parse-record: ## PY9b: the tree check with its known file rewritten; a file of no class exits 3 (bin/repr-python parse-check --record; CORPUS=a b)
	bin/repr-python parse-check --record $(CORPUS)
repr-python-ast-check: ## PY9: pyi's _ast on the native reader, its answers equal to CPython's compile() (bin/repr-python ast-check)
	bin/repr-python ast-check
repr-python-records-record: ## queue 213: the oracle's records (test/python/records/) made by the checks with python3, by hand on the main host (bin/repr-python records record; CORPUS=a b, outcomes)
	bin/repr-python records record $(CORPUS)
repr-python-records-verify: ## queue 213: the records against python3 afresh, the oracle tier's (bin/repr-python records verify; CORPUS=a b, SAMPLE=N)
	bin/repr-python records verify $(if $(SAMPLE),--sample $(SAMPLE)) $(CORPUS)
pyi-gen: ## PY4: the synthetic Python corpus written into test/python/synth/ by test/python/gen.ae on stage 0 (bin/pyi gen)
	bin/pyi gen
pyi-gen-check: ## PY4: the synthetic corpus generated again equal to the committed one, every ast node class and builtin method covered (bin/pyi gen --check)
	bin/pyi gen --check
pyi-record-ref: ## PY4: CPython 3.14.10's reference runs (PYTHONHASHSEED=0, twice) of the synthetic corpus, the samples and Lib/test's language core per test method (bin/pyi record-ref)
	bin/pyi record-ref
pyi-record-ref-check: ## PY4: two more runs reproducing every reference of test/python/ref-cpython314*.edn (bin/pyi record-ref --check)
	bin/pyi record-ref --check
pyi-scope-check: ## PY5a: every read file's symbol table by pyi's scope analysis equal to CPython's (bin/pyi scope-check; CORPUS=a b)
	bin/pyi scope-check $(CORPUS)
pyi-compile-check: ## PY5a: every read file compiled to pyi's IR, the IR verified, compile errors judged on CPython's (bin/pyi compile-check; CORPUS=a b; FULL=--full: the forms of mode :full)
	bin/pyi compile-check $(FULL) $(CORPUS)

repr-ocaml-c2j-check: ## repr/ocaml's namespaces and arbace.o2j compiled by c2j alone (no gate step: OC165 (a) embeds oi alone; bin/repr-ocaml c2j-check)
	bin/repr-ocaml c2j-check

pyi-run: ## PY5b0: a Python program run by pyi's runtime on goi (bin/pyi run; FILE=prog.py)
	bin/pyi run $(FILE)

pyi-repl: ## PY5e: pyi's REPL on stdin, python3's basic REPL (bin/pyi repl)
	bin/pyi repl

pyi-repl-check: ## PY5e: test/python/pyi/*.in fed to pyi's REPL and to python3 -q -i, the sessions equal (bin/pyi repl --check)
	bin/pyi repl --check

pyi-lib-test: ## PY5e: Lib/test's 11 language-core modules run by pyi, judged per method against 177's references, test/python/divergences.edn's classes and the check's record (bin/pyi lib-test)
	bin/pyi lib-test

pyi-lib-test-record: ## PY6a: the same run, the record's rows of its modules written again (exit 3 on a method of no class; bin/pyi lib-test --record)
	bin/pyi lib-test --record

pyi-lib-test-oracle: ## PY5e: the lib-test judge's control: the driver run by python3, every method equal (bin/pyi lib-test --oracle)
	bin/pyi lib-test --oracle

pyi-runtime-print: ## PY5b0: go/arbace/py printed as a Go module into .tmp/repr-python/pyi/runtime to edit (bin/pyi runtime print)
	bin/pyi runtime print

pyi-runtime-read: ## PY5b0: the edited runtime's Go read back into go/arbace/py (bin/pyi runtime read)
	bin/pyi runtime read

pyi-runtime-vet: ## PY5b0: the runtime's Go being edited gofmt clean, go vet and go test by TamaGo's go (bin/pyi runtime vet)
	bin/pyi runtime vet

pyi-runtime-check: ## PY5b0: the runtime's forms stable, its operations the IR's, test/python/pyi run equal to the oracle (bin/pyi runtime check)
	bin/pyi runtime check
pyi-runtime-tables: ## queue 213: the generated Unicode and CJK tables against tools/pyi's generators (python3: the oracle tier's) (bin/pyi runtime tables)
	bin/pyi runtime tables

pyi-aot: ## PY8: a Python program compiled by pyi's AOT (the IR to Go forms, TamaGo's go) and run (bin/pyi aot; FILE=prog.py)
	bin/pyi aot $(FILE)

pyi-aot-check: ## PY8: the synthetic corpus and the samples compiled, against CPython's references, the loop and pyi on goi (bin/pyi check --aot)
	bin/pyi check --aot

pyi-aot-check-record: ## PY8: the same, its results recorded into test/python/check-aot-linux-ARCH.edn (bin/pyi check --aot --record)
	bin/pyi check --aot --record

pyi-check: ## PY7: Lib/test under pyi, every method by its own verdict (the inventory test/python/universe-cpython314.edn), every non-pass in a class of test/python/divergences.edn, against the record (bin/pyi check; CORPUS=a,b: --corpus; ONLY=FILE: a selection)
	bin/pyi check $(if $(CORPUS),--corpus $(CORPUS)) $(if $(ONLY),--only $(ONLY))

pyi-check-record: ## PY7: the same over the whole universe, test/python/check-lib-test-linux-amd64.edn written (the main host's; bin/pyi check --record)
	bin/pyi check --record

pyi-records: ## queue 321: the eval and AOT cells' records night in one command (the main host's, linux/amd64): check --aot --record, check --fresh --record on the checkout's runtime, the :until dropped, bin/reap --record, bin/crops-score --record (bin/pyi records)
	bin/pyi records

pyi-records-slice: ## queue 321: its dry run over every Nth program and module (SLICE=20), the records under .tmp, read by bin/reap and bin/crops-score through an overlay (bin/pyi records --slice N)
	bin/pyi records --slice $(or $(SLICE),20)

pyi-universe: ## queue 256: Lib/test's universe as data, test/python/universe-cpython314.edn, from CPython's recorded runs (bin/pyi universe; record-ref writes it)
	bin/pyi universe

pyi-universe-check: ## queue 256: the universe written afresh equal to the committed one byte for byte, its negative control (bin/pyi universe --check; seconds)
	bin/pyi universe --check

pyi-divergences: ## PY7: the check's record classified by test/python/divergences.edn, no run (bin/pyi divergences)
	bin/pyi divergences

pyi-cover: ## PY7: the coverage subset: the cover run, its blocks, the subset into corpora.edn (bin/pyi cover run, blocks, subset --write)
	bin/pyi cover run && bin/pyi cover blocks && bin/pyi cover subset --write

pyi-c2j-check: ## queue 206: arbace/python's and arbace/repr/python's namespaces compiled by c2j alone, as the re-seed's build would compile them, and its negative control (bin/pyi c2j-check; 20 s, 3 GB)
	bin/pyi c2j-check
pyi-table-check: ## queue 214: pyi's runtime (arbace/py, libm) and ci's back end listed in goi's table, checked by goi's checker in the four configurations (bin/pyi table-check; linux's need bin/goi table-configs)
	bin/pyi table-check
pyi-clib-build: ## queue 208: a C library core of pyi (tools/pyi/clib/LIB) built by ci's builder into its node program, go/arbace/clib/LIB (bin/pyi-clib build; LIB=bzip2)
	bin/pyi-clib build $(or $(LIB),bzip2)
pyi-clib-verify: ## queue 208: the C library's node program built afresh, equal to the committed go/arbace/clib/LIB byte for byte (bin/pyi-clib verify; LIB=bzip2)
	bin/pyi-clib verify $(or $(LIB),bzip2)
pyi-clib-undefined: ## queue 481: the committed node program's undefined data symbols (status 1 when one is not the linker's own) (bin/pyi-clib undefined; LIB=ctypestest)
	bin/pyi-clib undefined $(or $(LIB),ctypestest)
pyi-clib-exe: ## queue 489: a program's committed node program compiled by cf2g and TamaGo's go, kept by key (bin/pyi-clib exe; LIB=pytokenizer: lex-check's own reference)
	bin/pyi-clib exe $(or $(LIB),pytokenizer)
pyi-aot-lock-test: ## queue 481: two pyi runs of one checkout rebuild the AOT module once (aot_module's lock), with its negative control; rebuilds the module (test/python/aot-lock-test.bash; no gate step)
	test/python/aot-lock-test.bash

pyi-bytecode-check: ## queue 229: code objects of the view of CPython's bytecode against python3's (bin/pyi bytecode-check)
	bin/pyi bytecode-check

python-essential: ## PY10: Python's essential chain as the gate's proposed steps run it (doc/python/PY11-PREP.md): the spec, the samples, both round trips and the front end on samples, synthetic and errors, then test/python/essential-aot.txt compiled and on the loop (bin/repr-python, bin/pyi; about a minute warm)
	bin/repr-python spec-check
	bin/repr-python samples
	bin/repr-python roundtrip samples
	bin/repr-python roundtrip --text samples
	bin/pyi gen --check
	bin/pyi golden
	bin/pyi universe --check
	bin/pyi scope-check samples synthetic errors
	bin/pyi runtime gen-tables
	bin/pyi compile-check --full samples synthetic errors
	bin/pyi check --aot --no-pyi --only-list test/python/essential-aot.txt

pyi-golden: ## queue 247: the programs' own verdict: test/python/golden's reviewed expected outputs against their reviews, CPython's recorded runs and the awk models, with negative controls (bin/pyi golden; seconds)
	bin/pyi golden

pyi-bench: ## PY8: pyperformance's pure benchmarks run by CPython, compiled and on the loop, the seconds (bin/pyi bench)
	bin/pyi bench

pyi-bench-record: ## PY8: the same, recorded into test/python/bench-aot-linux-ARCH.edn (bin/pyi bench --record)
	bin/pyi bench --record

repr-ocaml-check: ## O2's check: the round trip over the default corpora and over the spec's worked examples (bin/repr-ocaml check)
	bin/repr-ocaml check

## OCaml's row of the REAP matrix and its gate steps (O8, doc/ocaml/OCAML-SURVEY.md, "As built: O8 (write-ahead)")
.PHONY: j2g-unit jrt-manifest
.PHONY: bytecode-check bytecode-record repr-jvm-unit repr-jvm-corpus-list repr-jvm-corpus-check repr-jvm-corpus-make repr-jvm-roundtrip repr-jvm-record repr-jvm-symbolic repr-jvm-classfile-check repr-jvm-checks repr-jvm-checks-corpora repr-jvm-checks-oracle jvmi-make jvmi-check jvmi-three-ways jvmi-subsets jvmi-night-whole jvmi-night javad-convert javad-verify javad-build javad-check
.PHONY: program-mutant build-go-mutant-test build-go-print-cache-test
.PHONY: repr-ocaml-record-results ocaml-read-essential oi-essential oi-divergences-all ocaml-essential ocaml-judges
repr-ocaml-record-results: ## the round trip over every corpus at every level, recording the read and print levels' test/ocaml/{read,print}-results.edn (bin/repr-ocaml roundtrip --cmi --record-results all)
	bin/repr-ocaml roundtrip --cmi --record-results all
ocaml-read-essential: ## repr/ocaml's essential step: the pins, the samples' and the stdlib's round trip at every level, the spec's examples, the embedding check (bin/repr-ocaml)
	bin/repr-ocaml corpus check && bin/repr-ocaml roundtrip --cmi samples stdlib && bin/repr-ocaml roundtrip --spec && bin/repr-ocaml spec-check && bin/repr-ocaml embed-check
oi-essential: ## oi's essential step (OC67 (a)): the package's tests, the REPL's session, the check's basic and effects directories with the control (test/ocaml/essential-check.txt) (bin/oi)
	bin/oi test && bin/oi repl-check && bin/oi check --only-list test/ocaml/essential-check.txt
oi-divergences-all: ## OC160 (a): the four judgments of oi's committed records, no runs (bin/oi divergences [--aot], bin/oi suite divergences [--aot])
	bin/oi divergences && bin/oi divergences --aot && bin/oi suite divergences && bin/oi suite divergences --aot
ocaml-essential: oi-essential oi-divergences-all ocaml-read-essential ## OCaml's three essential steps, one after another (about 2.5 minutes)
ocaml-judges: ## OC120 (b), OC130 (b), OC112 (b): the judges' and levels' tests, the dumps' determinism, the expect check against test/ocaml/ref-expect.edn (bin/oi judges-test)
	bin/oi judges-test

## The host and housekeeping
alpine-check: ## one minimal apk add line reinstalls exactly the host's packages (bin/alpine-env check)
	bin/alpine-env check
alpine-test: ## bin/alpine-env's offline verbs over fabricated apk databases (test/alpine-env/test.bash)
	bash test/alpine-env/test.bash
clean: ## remove target/ (rebuilt by the next build; .tmp/ and the gate's cache kept)
	rm -rf target
repr-scheme-fetch: ## fetch and pin repr/scheme's corpora (Racket's and Larceny's R6RS tests, Chibi's R7RS tests; whimsical checked in place) into .tmp/scheme/corpora/ (bin/repr-scheme corpus fetch)
	bin/repr-scheme corpus fetch
repr-scheme-ucd-fetch: ## fetch and pin the Unicode Character Database 16.0.0's files repr/scheme's Unicode data are made from into .tmp/scheme/ucd-16.0.0 (bin/repr-scheme ucd fetch; SCS9 (c))
	bin/repr-scheme ucd fetch
repr-scheme-ucd-check: ## regenerate repr/scheme's and si's Unicode data from the pinned UCD 16.0.0 and compare them byte for byte (bin/repr-scheme ucd check)
	bin/repr-scheme ucd check
repr-scheme-check: ## repr/scheme against Chez 10.3.0: every corpus file and probe read and written equal, the lexical classes scanned over all Unicode scalar values (bin/repr-scheme check)
	bin/repr-scheme check
repr-scheme-check-quick: ## the same without the scans (bin/repr-scheme check --quick)
	bin/repr-scheme check --quick
repr-scheme-record: ## the same, rewriting test/scheme/check-known.edn and the read level's record test/scheme/check-read-results.edn (bin/repr-scheme check --record)
	bin/repr-scheme check --record
repr-scheme-spec: ## doc/scheme/SPEC.md's examples: the Scheme text read, equal to the forms beside it (bin/repr-scheme spec-check)
	bin/repr-scheme spec-check

repr-scheme-c2j-check: ## repr/scheme's and si's tools' namespaces compiled by c2j alone, as the re-seed's build will compile them (the essential step scheme-c2j; bin/repr-scheme c2j-check)
	bin/repr-scheme c2j-check
repr-scheme-roundtrip: ## repr/scheme's :full and layout printer: every corpus file and probe printed back byte for byte, the layout read back equal (bin/repr-scheme roundtrip)
	bin/repr-scheme roundtrip
si-vendor-verify: ## Scheme's expander: the vendored psyntax's forms (scheme/psyntax/) printed back to their pinned originals, byte for byte (bin/si vendor verify)
	bin/si vendor verify
si-boot: ## psyntax's bootstrap on Chez 10.3.0: scheme/psyntax/psyntax.pp.ae made again from the forms and the patches (bin/si boot)
	bin/si boot
si-boot-check: ## the same into .tmp/si/boot, compared with the committed psyntax.pp.ae (bin/si boot --check)
	bin/si boot --check
si-test: ## the expander's own tests (test/scheme/expand/): expanded and run on the bootstrap host against Chez's recorded runs, and against Chez's expand (bin/si test)
	bin/si test
si-test-record: ## the same, recording Chez's runs first (bin/si test --record)
	bin/si test --record
si-fixpoint: ## psyntax on Arbace expands psyntax's own sources to the core forms of scheme/psyntax/psyntax.pp.ae, up to gensyms' names (bin/si fixpoint)
	bin/si fixpoint
si-unit: ## si's runtime's unit tests: go/arbace/scm printed by repr/go and tested by TamaGo's go (bin/si unit)
	bin/si unit
si-light: ## si's light driver (arbace/scm alone, no Arbace build) into .tmp/si/si-light (bin/si light)
	bin/si light
si-interp-check: ## SC240: psyntax.pp.ss generated into the program's resources and loaded from them, scminterp with a stand-in jrt, the test samples through it (bin/si interp-check)
	bin/si interp-check
si-test-si: ## the expander's own tests run on si, judged against Chez's recorded runs (bin/si test --si)
	bin/si test --si
si-check: ## si's check: the R6RS suites' run programs and si's own on si against Chez's recorded runs, every non-pass in a class (bin/si check)
	bin/si check
si-check-record-ref: ## the same, recording Chez's runs first (bin/si check --record-ref)
	bin/si check --record-ref
si-srfi: ## the SRFIs 1, 13, 14, 26, 39, 69, 98, 125, 128, 133, 158 as libraries (scheme/lib/srfi/): their test programs run on si (bin/si srfi)
	bin/si srfi

si-srfi-record: ## the SRFIs' programs run and their counted checks recorded (bin/si srfi --record, test/scheme/check-srfi-linux-amd64.edn)
	bin/si srfi --record
si-aot-check: ## si's AOT check: the check's programs compiled (SM7) and run, judged as si's, compared with the interpreted runs (bin/si check --aot)
	bin/si check --aot
si-aot-check-record: ## the same, recording test/scheme/check-aot-linux-amd64.edn (bin/si check --aot --record)
	bin/si check --aot --record
si-srfi-aot: ## the SRFIs' test programs compiled and run, their output compared with si's interpreted run (bin/si srfi --aot)
	bin/si srfi --aot
si-bench: ## timings for the speed report: larceny's fib and the R6RS suite's programs on si, compiled, and on Chez (bin/si bench)
	bin/si bench
si-divergences: ## the recorded check's non-pass items by class (bin/si divergences)
	bin/si divergences
si-r7rs: ## Chibi's R7RS suite (r7rs-tests.scm) on si in R7RS mode with scheme/lib/scheme: one result a test, every failing test in a class (bin/si r7rs)
	bin/si r7rs

si-r7rs-record: ## the same, recording test/scheme/check-r7rs-linux-amd64.edn (bin/si r7rs --record)
	bin/si r7rs --record

si-ecraven: ## ecraven's r7rs-benchmarks on si, repetition count 1, each benchmark's own check (bin/si ecraven)
	bin/si ecraven

si-ecraven-record: ## the same, recording test/scheme/check-ecraven-linux-amd64.edn (bin/si ecraven --record)
	bin/si ecraven --record

si-r7rs-chez: ## Chibi's R7RS suite rewritten for Chez and run by Chez: its answer to each test (bin/si r7rs --chez)
	bin/si r7rs --chez

si-r7rs-chez-record: ## the same, recording test/scheme/ref-r7rs-chez.edn (bin/si r7rs --chez --record)
	bin/si r7rs --chez --record

si-r7rs-chibi: ## Chibi's R7RS suite run by Chibi-Scheme 0.12.0 (the host's chibi-scheme, test/scheme/chibi/driver.scm): its answer to each test (bin/si r7rs --chibi)
	bin/si r7rs --chibi

si-r7rs-chibi-record: ## the same, recording test/scheme/ref-r7rs-chibi.edn (bin/si r7rs --chibi --record)
	bin/si r7rs --chibi --record

si-r7rs-chibi-test: ## Chibi's R7RS suite with Chibi's own (chibi test) (scheme/vendor/chibi), its tests compared with SM8's library's (bin/si r7rs --chibi-test)
	bin/si r7rs --chibi-test

si-r7rs-chibi-test-record: ## the same, recording test/scheme/check-r7rs-chibi-test-linux-amd64.edn (bin/si r7rs --chibi-test --record)
	bin/si r7rs --chibi-test --record

si-chibi-tests: ## Chibi's own tests of the vendored libraries (diff, optional, term ansi) on si and on Chibi, test by test (bin/si chibi-tests)
	bin/si chibi-tests

si-chibi-tests-record: ## the same, recording test/scheme/check-chibi-tests-linux-amd64.edn (bin/si chibi-tests --record)
	bin/si chibi-tests --record

si-ecraven-chez: ## ecraven's r7rs-benchmarks on Chez through the R7RS libraries' Chez variants: the reference's answers and times (bin/si ecraven --chez)
	bin/si ecraven --chez

si-ecraven-chez-record: ## the same, recording test/scheme/ref-ecraven-chez.edn (bin/si ecraven --chez --record)
	bin/si ecraven --chez --record

si-ecraven-chibi: ## ecraven's r7rs-benchmarks on Chibi-Scheme 0.12.0 (the host's chibi-scheme): the second reference's answers and times (bin/si ecraven --chibi)
	bin/si ecraven --chibi

si-ecraven-chibi-record: ## the same, recording test/scheme/ref-ecraven-chibi.edn (bin/si ecraven --chibi --record)
	bin/si ecraven --chibi --record

si-mats: ## Chez's mats on si: each mat run in an environment of (chezscheme) (si's subset) and the harness, under the watchdog; a mat that does not expand has its clauses run alone (bin/si mats)
	bin/si mats

si-mats-record: ## the same, recording test/scheme/check-mats-linux-amd64.edn (bin/si mats --record)
	bin/si mats --record

si-corpora-files: ## every file of Chez's mats, ecraven's benchmarks and Chibi's suite in a result or a class (arbace.scheme.corpora files)
	bin/si corpora files

si-corpora-divergences: ## the SM8 corpora's recorded non-pass items by class (arbace.scheme.corpora divergences)
	bin/si corpora divergences

## Scheme's row of the REAP matrix and its gate steps (SM9, doc/scheme/SCHEME-SURVEY.md, "As built: SM9 (write-ahead)")
repr-scheme: ## repr/scheme's two levels against their records: the read check against Chez (bin/repr-scheme check) and the round trip (bin/repr-scheme roundtrip)
	bin/repr-scheme check && bin/repr-scheme roundtrip
repr-scheme-roundtrip-record: ## the round trip, recording the print level's test/scheme/roundtrip-results.edn (bin/repr-scheme roundtrip --record)
	bin/repr-scheme roundtrip --record
si-essential: ## si's essential step: the runtime's unit tests, the expander's tests on si, the check's essential subset (test/scheme/essential-check.txt), Chibi's R7RS suite, the SRFIs (bin/si)
	bin/si unit && bin/si test --si && bin/si check --only test/scheme/essential-check.txt && bin/si r7rs && bin/si srfi
si-aot-essential: ## si's AOT essential subset (test/scheme/essential-aot.txt) compiled, against the record and the interpreted runs of si-essential (bin/si check --aot --only)
	bin/si check --aot --only test/scheme/essential-aot.txt
scheme-read-essential: ## repr/scheme's essential step: the read check and the round trip over every corpus but whimsical, the spec's examples, the corpora's files classed (bin/repr-scheme, bin/si corpora files)
	set -f; c='--corpus probes --corpus racket-r6rs --corpus larceny-r6rs --corpus chibi-r7rs --corpus srfi-*'; bin/repr-scheme check $$c && bin/repr-scheme roundtrip $$c && bin/repr-scheme spec-check && bin/si corpora files
scheme-essential: si-essential si-aot-essential scheme-read-essential ## Scheme's three essential steps, one after another (about 2.5 minutes)

si-check-suite: ## Racket's R6RS suite: every library and run.sps expanded by psyntax on Arbace (bin/si check-suite)
	bin/si check-suite
check-makefile: ## every bin/ script this Makefile's recipes run exists and is executable
	@missing=0; named=$$(grep -E '^[[:space:]]' $(firstword $(MAKEFILE_LIST)) | grep -oE '(^|[[:space:]=])bin/[a-z0-9-]+' \
	    | grep -oE 'bin/[a-z0-9-]+' | sort -u); \
	[ -n "$$named" ] || { echo "Makefile: no script named in its recipes: nothing is looked at" >&2; exit 1; }; \
	for s in $$named; do \
	  [ -x "$$s" ] || { echo "Makefile: $$s is not an executable script" >&2; missing=1; }; done; \
	exit $$missing

.PHONY: wai-light wai-check wai-essential wai-record wai-divergences wai-ops-check wai-go wai-go-essential wai-go-record wai-aot wai-aot-essential wai-aot-record wai-go-aot wai-go-aot-record wai-w2g-check wasm-shim-check
wai-light: ## wai, Arbace's WebAssembly engine (WA4, doc/wasm/WAI.md): its light driver built alone by TamaGo's go into .tmp/wai/wai (bin/wai light)
	bin/wai light
wai-check: ## the testsuite's scripts planned by arbace.wasm.check and run on wai, each command by its own assertion, against test/wasm/eval-results.edn (bin/wai check)
	bin/wai check
wai-essential: ## wai's essential subset, test/wasm/essential-eval.txt, with the negative controls (bin/wai essential)
	bin/wai essential
wai-record: ## wai's check recorded into test/wasm/eval-results.edn (bin/wai check --record)
	bin/wai check --record
wai-go: ## the Go run corpus (WA5): $GOROOT/test's run programs and Go's own small programs built for wasip1 and run on wai under WASI preview 1, against gc's runs (bin/wai go)
	bin/wai go
wai-go-essential: ## the Go run corpus's essential part: goi's essential run programs and the own programs, with the negative controls (bin/wai go --essential)
	bin/wai go --essential
wai-go-record: ## the Go run corpus recorded into test/wasm/go-results.edn (bin/wai go --record)
	bin/wai go --record
wai-divergences: ## the eval record's non-passes against test/wasm/divergences-eval.edn (bin/wai divergences)
	bin/wai divergences
wai-ops-check: ## wai's instruction table against repr/wasm's arbace/repr/wasm/ops.ae, row for row (bin/wai ops check)
	bin/wai ops check
wai-aot: ## w2g's AOT level (WA7): the testsuite's scripts run by AOT programs, every module translated by w2g and built by TamaGo's go, against test/wasm/aot-results.edn (bin/wai check --aot)
	bin/wai check --aot
wai-aot-essential: ## w2g's essential subset, test/wasm/essential-aot.txt, with the AOT controls (bin/wai aot-essential)
	bin/wai aot-essential
wai-aot-record: ## the AOT level recorded into test/wasm/aot-results.edn (bin/wai check --aot --record)
	bin/wai check --aot --record
wai-go-aot: ## the Go run corpus at AOT (WAS50, WAS51: its functions translated by shape, one AOT program a slice of 400), against test/wasm/go-aot-results.edn (bin/wai go --aot)
	bin/wai go --aot
wai-go-aot-record: ## the Go run corpus at AOT recorded (bin/wai go --aot --record)
	bin/wai go --aot --record
wai-w2g-check: ## w2g's bodies and wai's exports regenerated from exec.go and compared with the committed ones (bin/wai w2g check)
	bin/wai w2g check
wasm-shim-check: ## the shim's two static rows against Go's side alone: arbace.js's gojs import names against Go's //go:wasmimport gojs directives and wasm_exec.js's, its WebGPU nargs against wasm/demo/webgpu's operations, with test/wasm/controls-js.txt's static lines (bin/wasm check, which runs bin/wai shim-check); the js/wasm runs are jsi-shim-check's since JS7.4
	bin/wasm check

## MLIR's by-hand oracle: Homebrew's mlir-opt 23.1.7 on the user's Mac, run as a bundle (queue 633 G; doc/mlir/ORACLE.md; bin/repr-mlir oracle)
.PHONY: mlir-oracle-pack mlir-oracle-ingest mlir-oracle-judge mlir-oracle-selftest
mlir-oracle-pack: ## the oracle's bundle .tmp/mlir-oracle/mlir-oracle-bundle.tar.xz (7,507 cases and Arbace's samples, run.sh for macOS), deterministic, its SHA-256 printed (bin/repr-mlir oracle pack)
	bin/repr-mlir oracle pack
.PHONY: mlir-oracle-judge-bytecode
mlir-oracle-judge-bytecode: ## the bundle v2's bytecode runs (pack writes mlir-oracle-bundle-v2.tar.xz beside v1): our writer's bytes against mlir-opt's at the default version, 5 and 0, our reader of mlir-opt's bytes to the text's forms, classes and controls (bin/repr-mlir oracle judge --bytecode [--record]; exit 3 while no record with bytecode runs is ingested; queue 633 L6)
	bin/repr-mlir oracle judge --bytecode $(if $(RECORD),--record)
mlir-oracle-ingest: ## the Mac's results FILE=mlir-oracle-results.tar.xz checked against the bundle's manifest, unpacked and pinned in test/mlir/oracle-pin.edn (bin/repr-mlir oracle ingest FILE)
	bin/repr-mlir oracle ingest $(FILE)
mlir-oracle-judge: ## the record alone, no mlir-opt: our generic print against mlir-opt's modulo SSA names and the implicit module, classes and controls (bin/repr-mlir oracle judge [--record]; exit 3 while no record is ingested)
	bin/repr-mlir oracle judge $(if $(RECORD),--record)
mlir-oracle-selftest: ## the whole oracle chain without a Mac: run.sh under busybox sh with a stub mlir-opt, synthetic results ingested and judged, LABELLED a self-test, with the controls (bin/repr-mlir oracle selftest [--full])
	bin/repr-mlir oracle selftest $(if $(FULL),--full)
.PHONY: mlir-translate-check
mlir-translate-check: ## ML9: the llvm dialect translated to LLVM IR (arbace.mlir.llvm), Target/LLVMIR's sections judged by their own CHECK lines and its files by lit, against test/mlir/translate-results.edn, the classes and the negative controls (bin/repr-mlir translate check [--record]; RECORD=1)
	bin/repr-mlir translate check $(if $(RECORD),--record)
.PHONY: mlir-translate-intrinsics
mlir-translate-intrinsics: ## ML9: mlir/llvm-intrinsics.edn (the intrinsic ops' builders, the intrinsics' attributes) made again from the pin's .td files and compared byte for byte, with its negative control (bin/repr-mlir translate intrinsics [--record]; RECORD=1)
	bin/repr-mlir translate intrinsics $(if $(RECORD),--record)

.PHONY: mlir-import-check
mlir-import-check: ## ML9: LLVM IR imported into the llvm dialect (arbace.mlir.llvm-import), Target/LLVMIR/Import's sections judged by their own CHECK lines and its files by lit, against test/mlir/import-results.edn, the classes and the controls (bin/repr-mlir import check [--record]; RECORD=1)
	bin/repr-mlir import check $(if $(RECORD),--record)

.PHONY: mlir-import-intrinsics
mlir-import-intrinsics: ## ML9's import: the intrinsic table mlir/llvm-import-intrinsics.edn made afresh from the pinned .td files and compared (bin/repr-mlir import intrinsics check; GEN=1: gen)
	bin/repr-mlir import intrinsics $(if $(GEN),gen,check)

.PHONY: mlir-runner-check
mlir-runner-check: ## ML9: test/mlir-runner's programs (but eval's async five), a module in the llvm dialect on Arbace's mlir-runner (Q's translation, llvmi's lowering, ci with the runner utilities), any other on mliri, judged by their own CHECK lines against test/mlir/runner-results.edn, the classes and the controls (bin/repr-mlir runner check [--record]; RECORD=1)
	bin/repr-mlir runner check $(if $(RECORD),--record)

## JavaScript's corpora (JS0, doc/js/JS-SURVEY.md §8; bin/repr-js corpus)
.PHONY: js-corpus-fetch js-corpus-check js-corpus-list js-corpus-test
js-corpus-fetch: ## test262, TypeScript's cases and typescript-go fetched by their pins into the main checkout's .tmp/js-corpora, checked and stamped; ID=NAME one (needs the network; bin/repr-js corpus fetch)
	bin/repr-js corpus fetch $(ID)
js-corpus-check: ## the three fetched trees' commit and tree ids, QuickJS's module and Arbace's own files verified against their pins (bin/repr-js corpus check); ID=NAME one
	bin/repr-js corpus check $(ID)
js-corpus-list: ## the corpora's files as TSVs in .tmp/repr-js/lists with counts (test262's with each test's goals, negative, async, features, flags), ID=NAME one (bin/repr-js corpus list)
	bin/repr-js corpus list $(ID)
js-corpus-test: ## the fetch and check on a fabricated repository, the front matter's reader on fabricated files, and their negative controls; no network (bin/repr-js corpus test)
	bin/repr-js corpus test

.PHONY: js-reap-rows
js-reap-rows: ## JavaScript's REAP row's adapter: the read records as bin/reap reads them, test/js/read-reap.edn and print-reap.edn, from the records and known files alone (doc/js/ROW.md; CHECK=1: held to their regeneration, its controls; bin/repr-js reap-rows [--check])
	bin/repr-js reap-rows $(if $(CHECK),--check)

.PHONY: js-build js-check js-check-ts js-strip
js-build: ## jsi, the JavaScript front end's driver, built from its Go forms by TamaGo's go alone into .tmp/repr-js/jsi (bin/repr-js build)
	bin/repr-js build
js-check: ## the read level and round trip over test262, QuickJS, Arbace's own JavaScript and Bun's test files (JS11.1), judged by test262's metadata and the round trip, against test/js/read-results.edn; CORPUS=NAME one (bin/repr-js check)
	bin/repr-js check $(CORPUS)
js-check-ts: ## JS2: TypeScript's compiler and conformance cases read, round tripped and judged by their error baselines, each .ts unit stripped by jsi and the mirror, equal, and read back by JS1, against test/js/ts-results.edn (bin/repr-js check typescript)
	bin/repr-js check typescript
js-strip: ## JS2: a TypeScript file stripped to JavaScript, FILE=PATH, MIRROR=1 arbace.repr.js.strip's (bin/repr-js strip)
	bin/repr-js strip $(if $(MIRROR),--mirror) $(FILE)

.PHONY: js-page js-check-page
js-page: ## JS3: the page of the app in DIR=PATH (its page.edn) built by repr/js alone into OUT=PATH (default .tmp/repr-js/page/NAME): its TypeScript stripped, its imports resolved, printed, with index.html and manifest.edn (JS8.3: a page.edn with :engine true adds engine/, the switch, jsi's loader and jsi.wasm, ?engine=arbace); serve it with bin/wasm serve (bin/js page)
	bin/js page $(DIR) $(OUT)
.PHONY: js-page-serve
js-page-serve: ## JS8.3: the page of DIR=PATH built (bin/js page) and served on loopback, PORT=8080 by default (bin/wasm serve); on the Mac, forward the port and open http://localhost:PORT/ (test/js/mac/engine-checklist.md)
	bin/js page $(DIR) && bin/wasm serve .tmp/repr-js/page/$(notdir $(DIR)) $(or $(PORT),8080)
js-check-page: ## JS3: the page build's check over test/js/web/*: two builds equal, no host name or time, expected.sha256, two negative controls, the printed modules read back by JS1, jsi's strips equal to the mirror's; RECORD=1 writes the records (bin/repr-js check page)
	bin/repr-js check page $(if $(RECORD),--record)

.PHONY: repr-js-wgsl-check
repr-js-wgsl-check: ## JS7.6: WGSL read and printed: the crop's own shaders, WA12's and webgpu-samples' sample/**/*.wgsl (fetched by bin/repr-js corpus fetch), each round tripped (:full byte for byte, :lines to the same forms), with test/js/controls-wgsl.txt, against test/js/wgsl-results.edn (bin/repr-js check wgsl)
	bin/repr-js check wgsl

## jsi, JavaScript's interpreter (JS4, doc/js/SPEC.md §11; bin/jsi)
.PHONY: jsi-build jsi-run jsi-selfcheck jsi-check jsi-check-essential jsi-lower-check jsi-ucd-check jsi-ucd-pins jsi-ucd-fetch jsi-cases-gen jsi-aot-own jsi-check-aot jsi-page-check jsi-shim-check jsi-check-aot-essential jsi-program jsi-programs-check
jsi-build: ## jsi built from its Go forms (go/arbace/js, go/arbace/jsi) by TamaGo's go alone when its key changed; prints its path (bin/jsi build)
	bin/jsi build
jsi-run: ## FILE=PATH... run as scripts of one realm on test262's host (print and its host object), then the outcome; STRICT=1 strict (bin/jsi run)
	bin/jsi run $(if $(STRICT),--strict) $(FILE)
jsi-selfcheck: ## rt's own-verdict cases (test/js/jsi/*.txt, written from ECMA-262) with their negative controls, against test/js/check-selfcheck.edn; RECORD=1 writes it (bin/jsi selfcheck)
	bin/jsi selfcheck $(if $(RECORD),--record)
jsi-check: ## the eval level: test262's runs of JS4's directories, QuickJS's three tests and jsi's own run cases, judged by their own metadata, with the controls, against test/js/check-eval.edn; RECORD=1 writes it, ONLY=LIST the runs of LIST's paths (bin/jsi check)
	bin/jsi check $(if $(RECORD),--record) $(if $(ONLY),--only $(ONLY))
jsi-check-essential: ## the eval level's essential subset, test/js/essential-eval.txt, with the controls: every row passing and as recorded, about 10 s (bin/jsi check --essential)
	bin/jsi check --essential
jsi-lower-check: ## the lower level: every unit of JS4's directories lowered, verified and printed again equal, the table, the inventory and rt's cases' shape, against test/js/check-lower.edn; RECORD=1 writes it (bin/jsi lower-check)
	bin/jsi lower-check $(if $(RECORD),--record)
jsi-ucd-check: ## String's Unicode data and RegExp's property tables regenerated from UCD 17.0.0 (jdk26u's files and the four test/js/ucd.edn pins) and compared byte for byte, with the generator's controls, then the normalization test (bin/jsi ucd check)
	bin/jsi ucd check
jsi-ucd-pins: ## the four UCD 17.0.0 files jdk26u lacks and the license checked against test/js/ucd.edn's pins in the main checkout's .tmp/jsi/ucd-17.0.0, no network (bin/jsi ucd pins)
	bin/jsi ucd pins
jsi-ucd-fetch: ## fetch the four UCD 17.0.0 files jdk26u lacks and the license by test/js/ucd.edn's pins into .tmp/jsi/ucd-17.0.0, keeping only what matches (bin/jsi ucd fetch; JSS24, the user 2026-12-11)
	bin/jsi ucd fetch
jsi-cases-gen: ## JS9.1: rt's staged definitions (go/arbace/js/rt/nodes.ae, aot_cases.ae) generated by arbace.js.cases gen from the table and the cases and installed; CHECK=1 compares them with the committed files as data, with test/js/controls-gen.txt (bin/jsi cases gen|check)
	bin/jsi cases $(if $(CHECK),check,gen)
jsi-aot-own: ## JS9.2: jsi's own run cases and QuickJS's four tests built by js2g into one AOT program and run, none on the machine, with test/js/controls-aot.txt's own lines (bin/jsi aot-own)
	bin/jsi aot-own
jsi-check-aot: ## JS9.3-JS9.4: the AOT level: the eval level's runs built by js2g and TamaGo's go, each function's Go its shape's, in 19 slices of 5,000 runs, one build at a time beside the runs, and run, each judged by eval's verdict and the AOT rule (no function of a unit known at build on the machine), with test/js/controls-aot.txt, against test/js/check-aot.edn; about 23 minutes on 8 cores, 24 on 4, the whole tree 5.6 GiB at most; RECORD=1 writes it, ONLY=LIST the runs of LIST's paths (bin/jsi check --aot)
	bin/jsi check --aot $(if $(RECORD),--record) $(if $(ONLY),--only $(ONLY))
jsi-page-check: ## JS7.1-JS7.2: the page world's apps of test/js/web run headless on jsi's page world (go/arbace/js/page), each judged by its own expected/ statements (JS7.8: a non-pass classed by :ids in test/js/divergences-page.edn, nothing passing classed) (console, frames, writes, digests), with test/js/controls-page.txt, against test/js/page-results.edn; seconds; RECORD=1 writes it (bin/jsi page --check)
	bin/jsi page --check $(if $(RECORD),--record)
.PHONY: jsi-page-samples
jsi-page-samples: ## JS7.7: webgpu-samples' own-code samples (test/js/web/samples.edn) run on the page world, each stream against its digests, with the controls; RECORD=1 records (bin/jsi page --samples)
	bin/jsi page --samples $(if $(RECORD),--record) $(if $(ONLY),--only $(ONLY))
.PHONY: jsi-page-essential
jsi-page-essential: ## JS7.8: the page world's essential subset, test/js/essential-page.txt (the scene and the shim's hello), each row held to its record with its controls; seconds (bin/jsi page --check --essential)
	bin/jsi page --check --essential
jsi-shim-check: ## JS7.3: wai's 45 js/wasm runs on jsi's page world through the browser's own glue (WebAssembly's JS API over wai, go/arbace/js/page/wasm), judged by wai's statements, with test/wasm/controls-js.txt and test/js/controls-shim.txt, against test/js/shim-results.edn; about 25 s warm; RECORD=1 writes it and, since JS7.4, the scene's digests.edn (bin/jsi shim --check)
	bin/jsi shim --check $(if $(RECORD),--record)
jsi-check-aot-essential: ## JS9.6: the AOT level's essential subset, test/js/essential-aot.txt (1,037 runs) in one slice with every control of test/js/controls-aot.txt, each row equal to test/js/check-aot.edn's; about 40 s, 2.5 GiB (bin/jsi check --aot --essential)
	bin/jsi check --aot --essential
jsi-program: ## JS9.5: a JavaScript or TypeScript program DIR=... (DIR/program.edn's :entry and :goal, DIR/js/) built by js2g into one static executable, rt and the machine linked in; OUT=FILE names it (bin/jsi program)
	bin/jsi program $(DIR) $(if $(OUT),--out $(OUT))
jsi-programs-check: ## JS9.5, JS11.3: test/js/programs/'s samples and the guestbook (test/js/bun-apps/guestbook: two starts on one database, the page's digests) built and run, each judged by its want.out, status and no interpreted function, with test/js/controls-programs.txt, against test/js/programs-results.edn; seconds; RECORD=1 writes it (bin/jsi program --check)
	bin/jsi program --check $(if $(RECORD),--record)
.PHONY: jsi-program-bun
jsi-program-bun: ## JS11.3: a Bun app (DIR/program.edn with :bun true, e.g. test/js/bun-apps/guestbook) built on the Bun host, with bun:sqlite, into one static executable (bin/jsi program --bun DIR)
	bin/jsi program --bun $(DIR)

.PHONY: jsi-idl-check jsi-idl-gen
jsi-idl-check: ## JS7.5: the WebGPU IDL (go/arbace/js/page/idl/webgpu.ae) equal to the one extracted from gpuweb's pinned tree byte for byte, each source read, printed and read again, every name defined, with its two negative controls (bin/jsi idl check)
	bin/jsi idl check
jsi-idl-gen: ## JS7.5: go/arbace/js/page/idl/webgpu.ae generated from gpuweb's pinned spec/index.bs (its <script type=idl> blocks, includes in place) (bin/jsi idl gen)
	bin/jsi idl gen

.PHONY: jsi-wasm-build jsi-wasm-check
jsi-wasm-build: ## JS8.1: jsi.wasm, jsi in the page, built for js/wasm from jsi's print and kept by jsi's key (bin/jsi build --wasm)
	bin/jsi build --wasm
jsi-wasm-check: ## JS8.1, JS8.2: jsi.wasm in one page on jsi's page world against native jsi (the own run cases, test/js/essential-wasm.txt) and the scene on the page's objects, with the controls; JS8.3: the engine/ rows, the page build opened with ?engine=arbace, test/js/controls-engine.txt (bin/jsi wasm --check)
	bin/jsi wasm --check $(if $(RECORD),--record)
.PHONY: jsi-wasm-page
jsi-wasm-page: ## JS8.2: APP=NAME (or a page build) run by jsi.wasm on the page's objects through jsi's bridge, the console on stdout (bin/jsi wasm page)
	bin/jsi wasm page $(APP)

.PHONY: jsi-bun-run jsi-bun-check
jsi-bun-run: ## JS10.1: FILE=PATH run as Bun runs it on jsi's Bun host (go/arbace/js/bun), files only through mounts; MOUNT=GUEST=HOST[:ro] (bin/jsi bun run)
	bin/jsi bun run $(if $(MOUNT),--mount $(MOUNT)) $(FILE)
jsi-bun-check: ## JS10.1-JS10.10: the Bun samples (test/js/bun-apps: the notes server, the ledger on SQLite, the CLI and the rest; test/js/own/bun-*; a passing row classed fails), bun:test's own suite (test/js/bun-apps/tests), bun:sqlite's (test/js/bun-sqlite), process and Bun's (test/js/bun-proc), Node's modules' (test/js/bun-node) Bun.serve's and fetch's on loopback (test/js/bun-serve), the child bun's (test/js/bun-spawn: Bun.spawn and node:child_process in the sandbox), files', Glob's, the hashers' and Bun's utilities' (test/js/bun-io) and the WHATWG classes' (test/js/whatwg, rows web/*; its controls on the driver's --fault) judged by their statements, with test/js/controls-bun.txt, against test/js/bun-results.edn (bin/jsi bun --check)
	bin/jsi bun --check $(if $(RECORD),--record)
.PHONY: jsi-bun-check-essential
jsi-bun-check-essential: ## JS10.10: the Bun layer's essential subset, test/js/essential-bun.txt (a row a family and bun:test's suite) with the controls whose subject it names, each row held to test/js/bun-results.edn; about 5 s (bin/jsi bun --check --essential)
	bin/jsi bun --check --essential
.PHONY: jsi-bun-corpus-check
jsi-bun-corpus-check: ## JS11.1: Bun's own tests at eval, JSS71's 537 files of oven-sh/bun at bun-v1.4.5 each run by bun test on the Bun driver, one row a test, against test/js/check-bun.edn with test/js/controls-bun.txt's corpus-* controls; about 12 minutes on 4 jobs, 3 GiB a file; RECORD=1 records a whole run (bin/jsi bun check)
	bin/jsi bun check $(if $(RECORD),--record)
.PHONY: jsi-bun-corpus-aot-check
jsi-bun-corpus-aot-check: ## JS11.2: Bun's selection at AOT: each file's units known at build (a trace at eval, cached by key) built by js2g into the Bun driver's programs by slice, each file run as at eval, judged by the AOT rule and against eval's verdict row for row, test/js/check-bun-aot.edn and divergences-bun-aot.edn; about 31 minutes on 4 jobs (18 with the trace cached), 3 GiB a file; RECORD=1 records a whole run (bin/jsi bun check --aot)
	bin/jsi bun check --aot $(if $(RECORD),--record)
.PHONY: jsi-bun-aot-essential
jsi-bun-aot-essential: ## JS11.2: the AOT level's essential subset, test/js/essential-bun-aot.txt (9 files with the controls' subjects), about a minute, 1.6 GB (bin/jsi bun check --aot --only)
	bin/jsi bun check --aot --only test/js/essential-bun-aot.txt
.PHONY: jsi-bun-go-test
jsi-bun-go-test: ## JS10.7: the Bun host's HTTP/1.1 and WebSocket engine (go/arbace/js/bun/http) printed with its Go tests and run by go test, on loopback (bin/jsi bun --go-test)
	bin/jsi bun --go-test
.PHONY: jsi-bun-test
jsi-bun-test: ## JS10.2: FILES=... run by Arbace's bun:test on jsi's Bun host, one report line a test (PATH > describe > name, pass|fail|skip|todo, reason) (bin/jsi bun test)
	bin/jsi bun test $(if $(MOUNT),--mount $(MOUNT)) $(FILES)

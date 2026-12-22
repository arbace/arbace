# Item 406's rows: the lines of ci's checker's diagnostics after `#line` and GNU's linemarkers

c.judge-test `line-directive-presumed` reads each program at its options and takes the lines of the checker's errors (ci's
read, `arbace.c.run/read-unit`; a row under `-pedantic-errors` through the checker's pedantic mode with the read's lexical
notes, as the dg judge reads). answers.tsv: each row's gcc 15.2 and clang 23 columns as the main host gave them (x86_64, at their
pins: `-c`, every error line, its presumed file kept when the directive named one), and ci's column, which the test checks
against ci and against gcc's column with the files left out (ci writes `LINE: message` for the main file, doc/c/SPEC.md §10.3).
gcc is the reference (decision 86); clang's column is recorded, never followed.

- line-directive-error.c: data/c282's chk/ file (gcc's and clang's answers there, -std=gnu23, 2026-12-22 00:34 UTC).
- The others: data/c406's chk/ files, byte for byte (the answers relayed 2026-12-22 02:27 UTC). Their header comments are the
  VM's reading before the answers: line-macro.c's says the macro's `#line` is not read and gives 5 and 6; gcc and clang give
  900 and 901 (6.10.4p5's replacement, then `__LINE__` inside `#line __LINE__` is the presumed 901), which ci gives since
  item 406's second commit.
- line-file.c: the oracles split. gcc numbers 200 the line after the directive's end, past the block comment that spans a
  new-line inside it; clang numbers 200 the line after the `#line`'s own first line, so the assertion after the comment is 201
  for it. ci follows gcc.
- Under -pedantic-errors gcc and clang also refuse linemarker.c's line 3 ("style of line directive is a GCC extension"; clang's
  "this style of line directive is a GNU extension"), and pp-linemarker-line.c's: item 416's rows, ci's checker in gcc's words
  since then (its -pedantic-errors mode), and the two `#line` programs under -pedantic-errors, which gcc and clang accept. The
  test takes ci's lines in their order (the checker gives its lexical notes after its other errors).
- pp-line-inactive.c, pp-linemarker-line.c, pp-line-macro.c (item 414): data/c406's chk/ files, byte for byte; gcc and clang
  accept each at -std=c23 (`ok`: ci's checker reports no error), `__LINE__` being 6, 1000 and 900. Their header comments are
  the VM's reading at c406 (ci's preprocessor then numbered an inactive group's `#line` and read no linemarker's or macro's
  number); since item 414 the preprocessor numbers the lines after the directives it executes, its operands macro-replaced.

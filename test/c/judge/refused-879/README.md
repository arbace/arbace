# Two programs gcc 15.2 refuses (after-tag 271's family; 879's review 6, main's run, 2026-12-20)

Copied from the queue's data/879/review/. `c.judge-test/refused-879` requires ci to refuse each with gcc's message:

- fx1.c: a flexible array member initialized inside a union's member, "initialization of flexible array member in a nested context"
- q5.c: `sizeof(int [__attribute__((unused)) 3])` and `sizeof(int [const 3])`, "static or type qualifiers in non-parameter array declarator"

Their negative controls: test/c/synth/decl-parameters.c and decl-array-params-abstract.c (`[static 3]`, `[const 2]`, `[const
static 2]` on parameters, C11 6.7.6.3p7's forms; synth-c23's expectations are hand-worked, no gcc run is recorded for them), and
271's own cases. gcc's runs of the parameter forms and of the other refused shapes are owed (the branch's .tmp/for-main/271-array-quals/).

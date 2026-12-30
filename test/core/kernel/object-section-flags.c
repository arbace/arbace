/* A section's name that carries flags of its own for the assembler, which gcc writes as it stands (`.section own,"aw",@progbits #,"aw"`: the section
   own); rustc's would be a section of the whole name. No attribute of Rust's says it: such an object is the C shim's, a function refused
   (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-statics: first */
/* c2r-told: ok, all functions in Rust; in C: the static first: the section "own,\"aw\",@progbits #", whose name the assembler reads as more than a name */
/* c2r-mutant: section-flags */
__attribute__((__section__("own,\"aw\",@progbits #"))) int first = 3;
int read_first(void) { return first; }

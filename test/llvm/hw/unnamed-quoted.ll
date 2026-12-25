; a quoted empty name, `@""`: a name written and semantically missing, numbered as LLParser numbers it (NumberedVals.getNext(),
; llvm/lib/AsmParser/LLParser.cpp:1474-1478, 7227-7228); opt prints it back as `@N`, so the plain print is opt's, the full
; mode's text the original (llvm-verify-3-1224, after llvm/test/Assembler/skip-value-numbers-globals.ll)
; RUN: opt -passes=verify -disable-output %s
source_filename = "unnamed-quoted.ll"
@0 = global i8 0
@"" = global i8 1
@3 = global i8 2
@"" = global i8 3
declare ptr @""(ptr)
define void @use(ptr %p) {
  store ptr @1, ptr %p
  store ptr @4, ptr %p
  %q = call ptr @5(ptr %p)
  ret void
}

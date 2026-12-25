; module asm as LLParser::parseModuleAsm reads it (LLParser.cpp:642-686): a string or more, each a line; a repeated property's
; last value, an empty one none, in getAsStrings' order; a new line inside a string (llvm-module-asm-1224)
; RUN: opt -passes=verify -disable-output %s
source_filename = "module-asm.ll"
module asm ".globl one"
module asm "two = 2" "three = 3"
  "four = 4" ; a note between
  ""
module asm(target_cpu: "x86-64", target_features: "+sse2") "nop"
module asm(target_cpu: "a", target_features: "", target_cpu: "b") ".ascii \22\5C\\\09\22\0Anop\0A"
module asm(target_cpu: "") ""
@one = external global i8

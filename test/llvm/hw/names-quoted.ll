; a quoted name of digits is a name, no number; named metadata by its bytes, \XX one of them; an alias named `@""` has no number, and
; the numbers start over after it (LLParser.cpp:934, 1347; llvm-module-asm-1224)
; RUN: opt -passes=verify -disable-output %s
source_filename = "names-quoted.ll"
@a = global i8 0
@"" = alias i8, ptr @a
@"" = alias i8, ptr @a
@"7" = global i8 1
@7 = global i16 2
@"" = global i32 3
%"0" = type { i32, i8 }
%0 = type { i64 }
define ptr @f(ptr %"1", ptr %0) {
"2":
  store ptr @"7", ptr %"1"
  store ptr @7, ptr %0
  store ptr @8, ptr %0
  %x = load %"0", ptr %0
  %y = load %0, ptr %0
  br label %"3"
"3":
  br label %1
1:
  %"9" = load ptr, ptr %"1"
  ret ptr %"9"
}
!named\5C = !{!0}
!\61b = !{!0}
!a\2Eb\20c = !{!0}
!\37 = !{!0}
!0 = !{!"x"}

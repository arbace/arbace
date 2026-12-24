; clang 23.1.5 -target x86_64-linux-gnu -O1 of file-scope asm, cut small (llvm-module-asm-1224): two properties, a string a line
; RUN: opt -passes=verify -disable-output %s
source_filename = "module-asm.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

module asm(target_features: "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87", target_cpu: "x86-64")
    ".globl foo"
    "foo:"
    "\09.byte 0x2a, 0"
    ".weak later"

@foo = external local_unnamed_addr global i32, align 4

define dso_local i32 @load() {
  %1 = load i32, ptr @foo, align 4
  ret i32 %1
}

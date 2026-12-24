; An operand bundle that changes what the call does (llvm-silent-1224, R2): clang.arc.attachedcall, after which the call is
; followed by the named runtime call on its result (LangRef's "ObjC ARC Attached Call Operand Bundles"). Both roads dropped every
; bundle; one but the harmless (llvm-bundle-ok.ll's) is refused by name now: direct/bundle, and bundle by the composed path's
; lowering.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare ptr @objc_retainAutoreleasedReturnValue(ptr)

define ptr @h() {
  ret ptr null
}

define i32 @main() {
  %r = call ptr @h() [ "clang.arc.attachedcall"(ptr @objc_retainAutoreleasedReturnValue) ]
  ret i32 0
}

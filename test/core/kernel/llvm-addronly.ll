; Functions nothing defines whose addresses alone the module takes (837's review, L4; doc/core/SPEC.md §13.12): main stores
; addr_only_code's address in a volatile global and @table's initializer holds addr_only_init's; neither is called. C's link
; under the module's id refuses both by name (:link-unresolved): an address is a reference, as gcc's and lld's links refuse
; an undefined symbol whose address a kept function or object takes. bin/core-kernel llvm-sample requires exactly the two
; names; a rule that counted calls alone would link it. Not run.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@sink = global ptr null
@table = global [1 x ptr] [ptr @addr_only_init]

declare void @addr_only_code()
declare void @addr_only_init()

define i32 @main(i32 %argc, ptr %argv) {
entry:
  store volatile ptr @addr_only_code, ptr @sink
  ret i32 0
}

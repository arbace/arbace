; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34): bad_alloc thrown by the runtime's own operator new, whose unit (new_op.cc) has no
; landing pad: its call of __cxa_throw must still be tested for the exception (emit/*unwind-all*). Without it the run went on to the
; unreachable after the throw and trapped (cppi's runtime/library, 2026-12-23).
;   caught std::bad_alloc
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@_ZTISt9bad_alloc = external constant ptr
@.caught = private constant [11 x i8] c"caught %s\0A\00"

declare i32 @printf(ptr, ...) nounwind
declare ptr @_Znwm(i64)
declare ptr @__cxa_begin_catch(ptr) nounwind
declare void @__cxa_end_catch()
declare i32 @__gxx_personality_v0(...)

define i32 @main() personality ptr @__gxx_personality_v0 {
  %p = invoke ptr @_Znwm(i64 9223372036854775807) to label %ok unwind label %pad
ok:
  ret i32 1
pad:
  %l = landingpad { ptr, i32 } catch ptr @_ZTISt9bad_alloc
  %e = extractvalue { ptr, i32 } %l, 0
  %o = call ptr @__cxa_begin_catch(ptr %e)
  %vt = load ptr, ptr %o
  %s = getelementptr ptr, ptr %vt, i64 2
  %what = load ptr, ptr %s
  %w = call ptr %what(ptr %o) nounwind
  %n = call i32 (ptr, ...) @printf(ptr @.caught, ptr %w)
  call void @__cxa_end_catch()
  ret i32 0
}

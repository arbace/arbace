; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10; adopted from 820's review, M1):
; the dummy return of every result class: a struct, a small struct, an array, i128, i256, double, float, ptr, x86_fp80, i1, i16.
; Each function throws through a plain call and would return a nonzero value: unwound (an invoke into a catch) and, through a
; call site marked nounwind (no test: the protocol's dummy value seen; the flag then lowered by an invoke into a catch-all).
; Everything runs in body, called by main's invoke with a catch-all: the search phase raises the flag only for an exception that
; something takes (eh-search-1224), so those thrown at the nounwind call sites need a handler above; main's landing pad is never entered.
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/intrinsic: llvm.eh.typeid.for, met before any personality).
;   caught 1 1 1 1 1 1 1 1 1 1 1
;   dummies: s 0 0 | p 0 0 | a 0 0 0 | i128 0 0 | i256 0 0 | d 0 | f 0 | ptr null | f80 0 | i1 0 | i16 0
;   cleared 11
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; the fixtures' small Itanium ABI (test/core/kernel/llvm-eh-catch.ll's), with five types: A, B, C, D (each catching itself
; alone) and Base, whose __do_catch also takes an A (a base class of A). __cxa_throw and __cxa_rethrow end as libsupc++'s do
; (gcc-15.2.0/libstdc++-v3/libsupc++/eh_throw.cc, __cxa_throw and __cxa_rethrow, the pinned tarball of test/cpp/corpora.edn's
; :gcc-15.2.0): a raise that returns begins a catch and calls std::terminate
%ti = type { ptr }
@vt = private constant [5 x ptr] [ptr null, ptr null, ptr @ti_is_pointer, ptr null, ptr @ti_do_catch]
@vtBase = private constant [5 x ptr] [ptr null, ptr null, ptr @ti_is_pointer, ptr null, ptr @ti_do_catch_base]
@ti.A = constant %ti { ptr @vt }
@ti.B = constant %ti { ptr @vt }
@ti.C = constant %ti { ptr @vt }
@ti.D = constant %ti { ptr @vt }
@ti.Base = constant %ti { ptr @vtBase }
@caught = internal global ptr null
@.terminate = private constant [10 x i8] c"terminate\00"

declare ptr @calloc(i64, i64) nounwind
declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare void @exit(i32) nounwind
declare i32 @_Unwind_RaiseException(ptr)
declare i32 @_Unwind_Resume_or_Rethrow(ptr)
declare i32 @__gxx_personality_v0(...)
declare i32 @llvm.eh.typeid.for.p0(ptr)

define internal zeroext i1 @ti_is_pointer(ptr %t) nounwind {
  ret i1 false
}

define internal zeroext i1 @ti_do_catch(ptr %t, ptr %thrown, ptr %pp, i32 %outer) nounwind {
  %eq = icmp eq ptr %t, %thrown
  ret i1 %eq
}

define internal zeroext i1 @ti_do_catch_base(ptr %t, ptr %thrown, ptr %pp, i32 %outer) nounwind {
  %eq = icmp eq ptr %t, %thrown
  %isa = icmp eq ptr %thrown, @ti.A
  %r = or i1 %eq, %isa
  ret i1 %r
}

define ptr @__cxa_allocate_exception(i64 %n) nounwind {
  %sz = add i64 %n, 112
  %h = call ptr @calloc(i64 1, i64 %sz)
  %o = getelementptr i8, ptr %h, i64 112
  ret ptr %o
}

define void @__cxa_throw(ptr %o, ptr %t, ptr %dtor) {
  %h = getelementptr i8, ptr %o, i64 -112
  store ptr %t, ptr %h
  %ue = getelementptr i8, ptr %o, i64 -32
  store i64 5138137972254386944, ptr %ue
  %r = call i32 @_Unwind_RaiseException(ptr %ue)
  ; libsupc++'s __cxa_throw (eh_throw.cc): a raise that returns is an unwinding error, terminate a handler
  %b = call ptr @__cxa_begin_catch(ptr %ue)
  call void @_ZSt9terminatev()
  unreachable
}

define ptr @__cxa_begin_catch(ptr %ue) nounwind {
  store ptr %ue, ptr @caught
  %a = getelementptr i8, ptr %ue, i64 -8
  %p = load ptr, ptr %a
  ret ptr %p
}

define void @__cxa_end_catch() nounwind {
  ret void
}

define void @__cxa_rethrow() {
  %ue = load ptr, ptr @caught
  %none = icmp eq ptr %ue, null
  br i1 %none, label %term, label %raise
raise:
  %r = call i32 @_Unwind_Resume_or_Rethrow(ptr %ue)
  ; libsupc++'s __cxa_rethrow (eh_throw.cc): a raise that returns is an unwinding error, terminate a handler
  %b = call ptr @__cxa_begin_catch(ptr %ue)
  br label %term
term:
  call void @_ZSt9terminatev()
  unreachable
}

define void @_ZSt9terminatev() nounwind {
  %r = call i32 @puts(ptr @.terminate)
  call void @exit(i32 3)
  unreachable
}

define void @thrower(ptr %t, i32 %v) {
  %e = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %v, ptr %e
  call void @__cxa_throw(ptr %e, ptr %t, ptr null)
  unreachable
}

define void @noop() {
  ret void
}

@.sel = private constant [19 x i8] c"%s: %s (value %d)\0A\00"
@.neg = private constant [11 x i8] c"filter(<0)\00"
@.zero = private constant [11 x i8] c"cleanup(0)\00"
@.isA = private constant [7 x i8] c"type A\00"
@.isB = private constant [7 x i8] c"type B\00"
@.isC = private constant [7 x i8] c"type C\00"
@.isBase = private constant [10 x i8] c"type Base\00"
@.oth = private constant [6 x i8] c"other\00"

; report NAME SEL: the selector's class (LLVM's: <0 a filter, 0 a cleanup, else the type's llvm.eh.typeid.for)
define void @report(ptr %name, i32 %sel, i32 %v) nounwind {
entry:
  %ia = call i32 @llvm.eh.typeid.for.p0(ptr @ti.A)
  %ib = call i32 @llvm.eh.typeid.for.p0(ptr @ti.B)
  %ic = call i32 @llvm.eh.typeid.for.p0(ptr @ti.C)
  %ibase = call i32 @llvm.eh.typeid.for.p0(ptr @ti.Base)
  %neg = icmp slt i32 %sel, 0
  %z = icmp eq i32 %sel, 0
  %a = icmp eq i32 %sel, %ia
  %b = icmp eq i32 %sel, %ib
  %c = icmp eq i32 %sel, %ic
  %bs = icmp eq i32 %sel, %ibase
  %s1 = select i1 %bs, ptr @.isBase, ptr @.oth
  %s2 = select i1 %c, ptr @.isC, ptr %s1
  %s3 = select i1 %b, ptr @.isB, ptr %s2
  %s4 = select i1 %a, ptr @.isA, ptr %s3
  %s5 = select i1 %z, ptr @.zero, ptr %s4
  %s6 = select i1 %neg, ptr @.neg, ptr %s5
  %r = call i32 (ptr, ...) @printf(ptr @.sel, ptr %name, ptr %s6, i32 %v)
  ret void
}

; the thrown object's value from a landing pad's exception pointer (begin and end the catch)
define i32 @valof(ptr %x) nounwind {
  %o = call ptr @__cxa_begin_catch(ptr %x)
  %v = load i32, ptr %o
  call void @__cxa_end_catch()
  ret i32 %v
}
@.wrong = private constant [6 x i8] c"wrong\00"
%big = type { i64, i64, i64 }
%small = type { i32, i8 }

define %big @rs() {
  call void @thrower(ptr @ti.A, i32 1)
  ret %big { i64 7, i64 8, i64 9 }
}
define %small @rsm() {
  call void @thrower(ptr @ti.A, i32 1)
  ret %small { i32 7, i8 8 }
}
define [3 x i32] @ra() {
  call void @thrower(ptr @ti.A, i32 1)
  ret [3 x i32] [i32 7, i32 8, i32 9]
}
define i128 @r128() {
  call void @thrower(ptr @ti.A, i32 1)
  ret i128 123456789012345678901234567
}
define i256 @r256() {
  call void @thrower(ptr @ti.A, i32 1)
  ret i256 123456789012345678901234567890123456789
}
define double @rd() {
  call void @thrower(ptr @ti.A, i32 1)
  ret double 2.5
}
define float @rf() {
  call void @thrower(ptr @ti.A, i32 1)
  ret float 2.5
}
define ptr @rp() {
  call void @thrower(ptr @ti.A, i32 1)
  ret ptr @ti.A
}
define x86_fp80 @r80() {
  call void @thrower(ptr @ti.A, i32 1)
  ret x86_fp80 0xK4000A000000000000000
}
define i1 @r1() {
  call void @thrower(ptr @ti.A, i32 1)
  ret i1 true
}
define i16 @r16() {
  call void @thrower(ptr @ti.A, i32 1)
  ret i16 77
}

@.c = private constant [4 x i8] c" %d\00"
@.nl = private constant [2 x i8] c"\0A\00"
@.cau = private constant [7 x i8] c"caught\00"
@.d1 = private constant [74 x i8] c"dummies: s %lld %lld | p %d %d | a %d %d %d | i128 %llu %llu | i256 %llu \00"
@.d2 = private constant [55 x i8] c"%llu | d %g | f %g | ptr %s | f80 %g | i1 %d | i16 %d\0A\00"
@.null = private constant [5 x i8] c"null\00"
@.nonnull = private constant [8 x i8] c"nonnull\00"
@.cl = private constant [12 x i8] c"cleared %d\0A\00"

; invoke F, catch A, print its value
define void @inv(ptr %f) personality ptr @__gxx_personality_v0 {
entry:
  invoke void %f() to label %ok unwind label %lp
ok:
  %w = call i32 @puts(ptr @.wrong)
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.A
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  %r = call i32 (ptr, ...) @printf(ptr @.c, i32 %v)
  ret void
}

; each wrapper invokes its function with its own result type (an invoke of each class), the value dropped
define void @w_rs() personality ptr @__gxx_personality_v0 {
  %v = invoke %big @rs() to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup
  resume { ptr, i32 } %p
}
define void @w_rsm() {
  %v = call %small @rsm()
  ret void
}
define void @w_ra() {
  %v = call [3 x i32] @ra()
  ret void
}
define void @w_r128() personality ptr @__gxx_personality_v0 {
  %v = invoke i128 @r128() to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup
  resume { ptr, i32 } %p
}
define void @w_r256() {
  %v = call i256 @r256()
  ret void
}
define void @w_rd() {
  %v = call double @rd()
  ret void
}
define void @w_rf() {
  %v = call float @rf()
  ret void
}
define void @w_rp() {
  %v = call ptr @rp()
  ret void
}
define void @w_r80() personality ptr @__gxx_personality_v0 {
  %v = invoke x86_fp80 @r80() to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup
  resume { ptr, i32 } %p
}
define void @w_r1() {
  %v = call i1 @r1()
  ret void
}
define void @w_r16() {
  %v = call i16 @r16()
  ret void
}

define i32 @body() personality ptr @__gxx_personality_v0 {
entry:
  %c0 = call i32 (ptr, ...) @printf(ptr @.cau)
  call void @inv(ptr @w_rs)
  call void @inv(ptr @w_rsm)
  call void @inv(ptr @w_ra)
  call void @inv(ptr @w_r128)
  call void @inv(ptr @w_r256)
  call void @inv(ptr @w_rd)
  call void @inv(ptr @w_rf)
  call void @inv(ptr @w_rp)
  call void @inv(ptr @w_r80)
  call void @inv(ptr @w_r1)
  call void @inv(ptr @w_r16)
  %c1 = call i32 (ptr, ...) @printf(ptr @.nl)
  ; the dummies, each call site nounwind (no test after it): the flag stays set through them
  %s = call %big @rs() nounwind
  %sm = call %small @rsm() nounwind
  %a = call [3 x i32] @ra() nounwind
  %i = call i128 @r128() nounwind
  %j = call i256 @r256() nounwind
  %d = call double @rd() nounwind
  %f = call float @rf() nounwind
  %q = call ptr @rp() nounwind
  %e = call x86_fp80 @r80() nounwind
  %b = call i1 @r1() nounwind
  %h = call i16 @r16() nounwind
  %s0 = extractvalue %big %s, 0
  %s2 = extractvalue %big %s, 2
  %sm0 = extractvalue %small %sm, 0
  %sm1 = extractvalue %small %sm, 1
  %sm1x = zext i8 %sm1 to i32
  %a0 = extractvalue [3 x i32] %a, 0
  %a1 = extractvalue [3 x i32] %a, 1
  %a2 = extractvalue [3 x i32] %a, 2
  %ilo = trunc i128 %i to i64
  %ihs = lshr i128 %i, 64
  %ihi = trunc i128 %ihs to i64
  %jlo = trunc i256 %j to i64
  %jhs = lshr i256 %j, 192
  %jhi = trunc i256 %jhs to i64
  %fd = fpext float %f to double
  %qn = icmp eq ptr %q, null
  %qs = select i1 %qn, ptr @.null, ptr @.nonnull
  %ed = fptrunc x86_fp80 %e to double
  %bx = zext i1 %b to i32
  %hx = zext i16 %h to i32
  %p1 = call i32 (ptr, ...) @printf(ptr @.d1, i64 %s0, i64 %s2, i32 %sm0, i32 %sm1x, i32 %a0, i32 %a1, i32 %a2, i64 %ilo, i64 %ihi, i64 %jlo)
  %p2 = call i32 (ptr, ...) @printf(ptr @.d2, i64 %jhi, double %d, double %fd, ptr %qs, double %ed, i32 %bx, i32 %hx)
  ; the flag is still set: an invoke takes its unwind edge
  invoke void @noop() to label %no unwind label %lp
no:
  %w = call i32 @puts(ptr @.wrong)
  br label %done
lp:
  %p = landingpad { ptr, i32 } catch ptr null
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  %pc = call i32 (ptr, ...) @printf(ptr @.cl, i32 11)
  br label %done
done:
  ret i32 0
}

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  %r = invoke i32 @body() to label %ok unwind label %lp
ok:
  ret i32 %r
lp:
  %p = landingpad { ptr, i32 } catch ptr null
  %w = call i32 @puts(ptr @.wrong)
  ret i32 3
}

; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10; adopted from 820's review, M1):
; may-unwind?: a callee nounwind by an attribute group, a call site nounwind by a group, an indirect call, an invoke of a
; nounwind callee while the flag is set, an empty inline asm, and an external callee that raises the flag
; (_Unwind_RaiseException, the eh layer's: every throw of the 13 goes through C++'s runtime, external to the module).
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/intrinsic: llvm.eh.typeid.for, met before any personality).
; Its control: DIRECT_EH_MUTANT=externals-nounwind (a call of a declared function taken as nounwind).
; Everything runs in body, called by main's invoke with a catch-all: the search phase raises the flag only for an exception that
; something takes (eh-search-1224), so liar's and five's, thrown at calls marked nounwind, need a handler above; the flag then
; set is lowered by clear, and main's landing pad is never entered.
;   liar returned 0
;   cleared 1
;   site returned 0
;   cleared 2
;   nothrow-invoke normal
;   cleared 3
;   indirect: caught 4
;   indirect-call: caught 5
;   raise: caught 6
;   after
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
attributes #0 = { nounwind }
attributes #1 = { nounwind uwtable }
@.wrong = private constant [6 x i8] c"wrong\00"
@.l = private constant [18 x i8] c"liar returned %d\0A\00"
@.s = private constant [18 x i8] c"site returned %d\0A\00"
@.cl = private constant [12 x i8] c"cleared %d\0A\00"
@.nn = private constant [22 x i8] c"nothrow-invoke normal\00"
@.ic = private constant [21 x i8] c"indirect: caught %d\0A\00"
@.icc = private constant [26 x i8] c"indirect-call: caught %d\0A\00"
@.rc = private constant [18 x i8] c"raise: caught %d\0A\00"
@.after = private constant [6 x i8] c"after\00"
@.raised = private constant [22 x i8] c"wrong: raise returned\00"
@fp = internal global ptr @thrower

; nounwind by a group, but it throws (UB in LLVM; the protocol: no test after a call of it)
define i32 @liar() #1 {
  call void @thrower(ptr @ti.A, i32 1)
  ret i32 7
}

define i32 @five() {
  call void @thrower(ptr @ti.A, i32 2)
  ret i32 5
}

define void @nothrow() #0 {
  ret void
}

; clear N: an invoke while the flag is set takes its unwind edge into a catch-all
define void @clear(i32 %n) personality ptr @__gxx_personality_v0 {
entry:
  invoke void @noop() to label %no unwind label %lp
no:
  %w = call i32 @puts(ptr @.wrong)
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr null
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  %r = call i32 (ptr, ...) @printf(ptr @.cl, i32 %n)
  ret void
}

define void @viafp(i32 %v) {
  %f = load ptr, ptr @fp
  call void %f(ptr @ti.A, i32 %v)
  call void asm sideeffect "", ""()
  %w = call i32 @puts(ptr @.wrong)
  ret void
}

; a throw whose raise is an external call: the test after it must return
define void @raise(i32 %v) {
  %o = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %v, ptr %o
  %h = getelementptr i8, ptr %o, i64 -112
  store ptr @ti.A, ptr %h
  %ue = getelementptr i8, ptr %o, i64 -32
  store i64 5138137972254386944, ptr %ue
  %r = call i32 @_Unwind_RaiseException(ptr %ue)
  %w = call i32 @puts(ptr @.raised)
  ret void
}

define i32 @body() personality ptr @__gxx_personality_v0 {
entry:
  %a = call i32 @liar()
  %pa = call i32 (ptr, ...) @printf(ptr @.l, i32 %a)
  call void @clear(i32 1)
  %b = call i32 @five() #0
  %pb = call i32 (ptr, ...) @printf(ptr @.s, i32 %b)
  call void @clear(i32 2)
  ; the flag set again, then an invoke of a nounwind callee: its normal edge
  %c = call i32 @five() #0
  invoke void @nothrow() to label %n1 unwind label %bad
n1:
  %pn = call i32 @puts(ptr @.nn)
  call void @clear(i32 3)
  %f = load ptr, ptr @fp
  invoke void %f(ptr @ti.A, i32 4) to label %bad2 unwind label %lp1
lp1:
  %p1 = landingpad { ptr, i32 } catch ptr @ti.A
  %x1 = extractvalue { ptr, i32 } %p1, 0
  %v1 = call i32 @valof(ptr %x1)
  %r1 = call i32 (ptr, ...) @printf(ptr @.ic, i32 %v1)
  invoke void @viafp(i32 5) to label %bad2 unwind label %lp2
lp2:
  %p2 = landingpad { ptr, i32 } catch ptr @ti.A
  %x2 = extractvalue { ptr, i32 } %p2, 0
  %v2 = call i32 @valof(ptr %x2)
  %r2 = call i32 (ptr, ...) @printf(ptr @.icc, i32 %v2)
  invoke void @raise(i32 6) to label %bad2 unwind label %lp3
lp3:
  %p3 = landingpad { ptr, i32 } catch ptr @ti.A
  %x3 = extractvalue { ptr, i32 } %p3, 0
  %v3 = call i32 @valof(ptr %x3)
  %r3 = call i32 (ptr, ...) @printf(ptr @.rc, i32 %v3)
  %af = call i32 @puts(ptr @.after)
  ret i32 0
bad:
  %pbad = landingpad { ptr, i32 } catch ptr null
  %wb = call i32 @puts(ptr @.wrong)
  ret i32 1
bad2:
  %wb2 = call i32 @puts(ptr @.wrong)
  ret i32 2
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

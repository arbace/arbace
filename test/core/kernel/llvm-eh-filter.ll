; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10; adopted from 820's review, M1):
; filter clauses (none in the four fixtures): LLVM's selector is negative when the exception is NOT one of the filter's types,
; and the clauses after an admitting filter are asked; an empty filter (throw()) rejects every exception.
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/intrinsic: llvm.eh.typeid.for, met before any personality).
; Its control: DIRECT_EH_MUTANT=filter-admits (a filter that never rejects).
; f2's exception, which its filter admits and its cleanup only passes by, has its handler in main: with none the search phase finds
; no taker and __cxa_throw terminates (eh-search-1224; libgcc's unwinder and libstdc++'s personality too: eh-search-fix-1225).
;   f-reject: filter(<0) (value 1)
;   f-admit2-cleanup: cleanup(0) (value 2)
;   f-admit-catch: type A (value 3)
;   f-empty: filter(<0) (value 4)
;   f-reject-second: filter(<0) (value 5)
;   f-admit-nomatch passed it on: caught 6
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
@.n1 = private constant [9 x i8] c"f-reject\00"
@.n2 = private constant [17 x i8] c"f-admit2-cleanup\00"
@.n3 = private constant [14 x i8] c"f-admit-catch\00"
@.n4 = private constant [8 x i8] c"f-empty\00"
@.n5 = private constant [16 x i8] c"f-reject-second\00"
@.n6 = private constant [37 x i8] c"f-admit-nomatch passed it on: caught\00"
@.wrong = private constant [6 x i8] c"wrong\00"
@.after = private constant [6 x i8] c"after\00"

define void @f1() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 1) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } filter [1 x ptr] [ptr @ti.B]
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  call void @report(ptr @.n1, i32 %s, i32 %v)
  ret void
}

define void @f2() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 2) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup filter [2 x ptr] [ptr @ti.B, ptr @ti.A]
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  call void @report(ptr @.n2, i32 %s, i32 %v)
  ret void
}

define void @f3() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 3) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } filter [1 x ptr] [ptr @ti.A] catch ptr @ti.A
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  call void @report(ptr @.n3, i32 %s, i32 %v)
  ret void
}

define void @f4() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 4) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup filter [0 x ptr] zeroinitializer
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  call void @report(ptr @.n4, i32 %s, i32 %v)
  ret void
}

; a catch that misses, then a filter that rejects (the filter after a catch)
define void @f5() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 5) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.B filter [2 x ptr] [ptr @ti.B, ptr @ti.C]
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  call void @report(ptr @.n5, i32 %s, i32 %v)
  ret void
}

; a filter that admits A and no other clause, no cleanup: no match, the exception goes on to the caller
define void @f6() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.A, i32 6) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } filter [1 x ptr] [ptr @ti.A]
  %c = call i32 @puts(ptr @.wrong)
  ret void
}

@.c6 = private constant [7 x i8] c"%s %d\0A\00"
define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  call void @f1()
  invoke void @f2() to label %f2ok unwind label %bad
f2ok:
  call void @f3()
  call void @f4()
  call void @f5()
  invoke void @f6() to label %no unwind label %lp
no:
  %w = call i32 @puts(ptr @.wrong)
  br label %done
lp:
  %p = landingpad { ptr, i32 } catch ptr null
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  %r = call i32 (ptr, ...) @printf(ptr @.c6, ptr @.n6, i32 %v)
  br label %done
bad:
  %pbad = landingpad { ptr, i32 } catch ptr null
  %wbad = call i32 @puts(ptr @.wrong)
  br label %done
done:
  %a = call i32 @puts(ptr @.after)
  ret i32 0
}

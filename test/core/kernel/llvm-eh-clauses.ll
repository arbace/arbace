; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10; adopted from 820's review, M1):
; cleanup with several catches, the clauses' order (two clauses that both take the exception: the first wins), an upcast,
; a typeid asked before any landing pad names the type, and an exception crossing three frames with a cleanup in two.
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/intrinsic: llvm.eh.typeid.for, met before any personality).
; Its control: DIRECT_EH_MUTANT=reverse-clauses (the clauses asked last first).
; m(D)'s exception, which none of its clauses takes, has its handler in main: with none the search phase finds no taker and
; __cxa_throw terminates (eh-search-1224; libgcc's unwinder and libstdc++'s personality too: eh-search-fix-1225).
;   m(A): type Base (value 1)
;   m(C): type C (value 2)
;   m(D): cleanup(0) (value 3)
;   m-order(A): type A (value 4)
;   m-order2(A): type Base (value 5)
;   cleanup in f3 sel 0
;   cleanup in f2 sel 0
;   main caught D 7 sel D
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
@.nm = private constant [5 x i8] c"m(A)\00"
@.nmc = private constant [5 x i8] c"m(C)\00"
@.nmd = private constant [5 x i8] c"m(D)\00"
@.no1 = private constant [11 x i8] c"m-order(A)\00"
@.no2 = private constant [12 x i8] c"m-order2(A)\00"
@.cl = private constant [22 x i8] c"cleanup in %s sel %d\0A\00"
@.f3n = private constant [3 x i8] c"f3\00"
@.f2n = private constant [3 x i8] c"f2\00"
@.mc = private constant [25 x i8] c"main caught D %d sel %s\0A\00"
@.dn = private constant [2 x i8] c"D\00"
@.xn = private constant [2 x i8] c"?\00"
@.after = private constant [6 x i8] c"after\00"
@.wrong = private constant [6 x i8] c"wrong\00"

; asked first, before any landing pad names D: its number on first use
define i32 @early() {
  %d = call i32 @llvm.eh.typeid.for.p0(ptr @ti.D)
  ret i32 %d
}

define void @m(ptr %name, ptr %t, i32 %v) personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr %t, i32 %v) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup catch ptr @ti.Base catch ptr @ti.B catch ptr @ti.C catch ptr @ti.A
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %w = call i32 @valof(ptr %x)
  call void @report(ptr %name, i32 %s, i32 %w)
  ret void
}

define void @mo(ptr %name, ptr %t, i32 %v) personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr %t, i32 %v) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.A catch ptr @ti.Base
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %w = call i32 @valof(ptr %x)
  call void @report(ptr %name, i32 %s, i32 %w)
  ret void
}

define void @mo2(ptr %name, ptr %t, i32 %v) personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr %t, i32 %v) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.Base catch ptr @ti.A
  %s = extractvalue { ptr, i32 } %p, 1
  %x = extractvalue { ptr, i32 } %p, 0
  %w = call i32 @valof(ptr %x)
  call void @report(ptr %name, i32 %s, i32 %w)
  ret void
}

define void @g3() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower(ptr @ti.D, i32 7) to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup catch ptr @ti.A catch ptr @ti.B
  %s = extractvalue { ptr, i32 } %p, 1
  %r = call i32 (ptr, ...) @printf(ptr @.cl, ptr @.f3n, i32 %s)
  resume { ptr, i32 } %p
}

define void @g2() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @g3() to label %ok unwind label %lp
ok:
  ret void
lp:
  %p = landingpad { ptr, i32 } cleanup
  %s = extractvalue { ptr, i32 } %p, 1
  %r = call i32 (ptr, ...) @printf(ptr @.cl, ptr @.f2n, i32 %s)
  resume { ptr, i32 } %p
}

define i32 @g1() {
  call void @g2()
  ret i32 42
}

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  %e = call i32 @early()
  call void @m(ptr @.nm, ptr @ti.A, i32 1)
  call void @m(ptr @.nmc, ptr @ti.C, i32 2)
  invoke void @m(ptr @.nmd, ptr @ti.D, i32 3) to label %mdok unwind label %bad
mdok:
  call void @mo(ptr @.no1, ptr @ti.A, i32 4)
  call void @mo2(ptr @.no2, ptr @ti.A, i32 5)
  %g = invoke i32 @g1() to label %no unwind label %lp
no:
  %w = call i32 @puts(ptr @.wrong)
  br label %done
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.B catch ptr @ti.D
  %s = extractvalue { ptr, i32 } %p, 1
  %isd = icmp eq i32 %s, %e
  %sn = select i1 %isd, ptr @.dn, ptr @.xn
  %x = extractvalue { ptr, i32 } %p, 0
  %v = call i32 @valof(ptr %x)
  %r = call i32 (ptr, ...) @printf(ptr @.mc, i32 %v, ptr %sn)
  br label %done
bad:
  %pbad = landingpad { ptr, i32 } catch ptr null
  %wbad = call i32 @puts(ptr @.wrong)
  br label %done
done:
  %a = call i32 @puts(ptr @.after)
  ret i32 0
}

; unwind-loops-1224: a throw inside a loop whose values the allocator holds in registers (doc/core/BACKEND-PILOT.md §30.2, a whole
; body's mapping: LLVM's loops are jumps, regs/plan's :body). An inner loop of no call works an i64 and a double hard, so they and
; the outer loop's are mapped; the outer loop invokes a callee that throws on odd i, and the landing pad reads every one of them,
; changes one and goes round again. The callee works integers and doubles in a loop of its own before it throws, held in the
; registers the caller's are (its own ;mapped line: its mapping covers the caller's), so the caller's values come back only by the
; stores before the call and the loads after it (--regs-no-call-store, no store before the call, and --regs-no-load, no load after
; it: the controls the row must fail, in its own functions). Emitted
; with --regs loop (;regs), and held to the registers its image maps (;mapped: the row's premise, bin/lib/core/regs-premise; a run
; on another processor fails until that processor's line is written).
;regs  loop
;mapped  arm64 cx$main x15 x4 x3 d24 d25 d26 d27
;mapped  arm64 maythrow x15 x4 x3 d24 d25 d26 d27 d28 d29 d30 d31
;mapped  amd64 cx$main r15 rdi xmm8 xmm9 xmm10 xmm11
;mapped  amd64 maythrow r15 rdi xmm8 xmm9 xmm10 xmm11 xmm12 xmm13 xmm14
;   normal 0 s 499500 f 1.7299 acc 499500 dacc 1.7299
;   caught 1 s 500500 f 2.7299 acc 1000001 dacc 4.4597
;   normal 2 s 501500 f 3.7299 acc 1501501 dacc 8.1896
;   caught 3 s 502500 f 4.7299 acc 2004002 dacc 12.9195
;   end acc 2004002 dacc 12.9195
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; the fixture's own Itanium ABI, as llvm-eh-catch.ll's
%ti = type { ptr }
@vt = private constant [5 x ptr] [ptr null, ptr null, ptr @ti_is_pointer, ptr null, ptr @ti_do_catch]
@ti.A = constant %ti { ptr @vt }
@caught = internal global ptr null
@.terminate = private constant [10 x i8] c"terminate\00"

declare ptr @calloc(i64, i64) nounwind
declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare void @exit(i32) nounwind
declare i32 @_Unwind_RaiseException(ptr)
declare i32 @__gxx_personality_v0(...)

define internal zeroext i1 @ti_is_pointer(ptr %t) nounwind {
  ret i1 false
}
define internal zeroext i1 @ti_do_catch(ptr %t, ptr %thrown, ptr %pp, i32 %outer) nounwind {
  %eq = icmp eq ptr %t, %thrown
  ret i1 %eq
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
define void @_ZSt9terminatev() nounwind {
  %r = call i32 @puts(ptr @.terminate)
  call void @exit(i32 3)
  unreachable
}

; i odd throws i, else returns 1; before either it works a loop of its own, three integers and four doubles, which the
; allocator holds in the registers it gave main's (its own ;mapped line): every one of them is overwritten before the throw, so
; main's values come back only by its stores before the invoke and its loads after it (--regs-no-call-store, --regs-no-load: the
; controls the row must fail; --regs-no-store leaves out the stores before a step, a poll's yield and a return alone)
@sink.i = internal global i64 0
@sink.f = internal global double 0.0
define i64 @maythrow(i32 %i) {
entry:
  %ei = sext i32 %i to i64
  %fi = sitofp i32 %i to double
  br label %work
work:
  %k = phi i64 [ 0, %entry ], [ %k1, %work ]
  %a = phi i64 [ 3, %entry ], [ %a1, %work ]
  %b = phi i64 [ 5, %entry ], [ %b1, %work ]
  %g = phi double [ 0.5, %entry ], [ %g1, %work ]
  %h = phi double [ 1.5, %entry ], [ %h1, %work ]
  %u = phi double [ 2.5, %entry ], [ %u1, %work ]
  %w = phi double [ 3.5, %entry ], [ %w1, %work ]
  %ab = add i64 %a, %b
  %a1 = add i64 %ab, %ei
  %b1 = xor i64 %b, %k
  %g1 = fadd double %g, %h
  %h1 = fmul double %h, 0.5
  %u1 = fadd double %u, %fi
  %w1 = fsub double %w, %g1
  %k1 = add i64 %k, 1
  %more = icmp slt i64 %k1, 37
  br i1 %more, label %work, label %decide
decide:
  %ib = add i64 %a1, %b1
  store i64 %ib, ptr @sink.i
  %fu = fadd double %u1, %w1
  %fh = fadd double %fu, %h1
  store double %fh, ptr @sink.f
  %odd = and i32 %i, 1
  %t = icmp ne i32 %odd, 0
  br i1 %t, label %throw, label %ret
throw:
  %e = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %i, ptr %e
  call void @__cxa_throw(ptr %e, ptr @ti.A, ptr null)
  unreachable
ret:
  ret i64 1
}

@.normal = private constant [42 x i8] c"normal %d s %ld f %.4f acc %ld dacc %.4f\0A\00"
@.caught = private constant [42 x i8] c"caught %d s %ld f %.4f acc %ld dacc %.4f\0A\00"
@.end = private constant [23 x i8] c"end acc %ld dacc %.4f\0A\00"

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  br label %outer
outer:
  %i = phi i32 [ 0, %entry ], [ %i1, %cont ]
  %acc = phi i64 [ 0, %entry ], [ %acc2, %cont ]
  %dacc = phi double [ 0.0, %entry ], [ %dacc2, %cont ]
  %ext = sext i32 %i to i64
  %fi = sitofp i32 %i to double
  br label %inner
inner:
  %j = phi i64 [ 0, %outer ], [ %j1, %inner ]
  %s = phi i64 [ 0, %outer ], [ %s1, %inner ]
  %f = phi double [ 0.0, %outer ], [ %f1, %inner ]
  %sj = add i64 %s, %j
  %s1 = add i64 %sj, %ext
  %fh = fmul double %f, 0.998
  %f1 = fadd double %fh, 0.004
  %j1 = add i64 %j, 1
  %more = icmp slt i64 %j1, 1000
  br i1 %more, label %inner, label %after
after:
  ; the inner loop's own values (j, s, f: the ones its mapping holds) live across the invoke, read after it on both ways, their slots
  ; never stored while the inner loop works them: they come back by the store before the call and the load after it alone
  ; (--regs-no-call-store, --regs-no-load), the callee having overwritten their registers
  %r = invoke i64 @maythrow(i32 %i) to label %ok unwind label %lpad
ok:
  %sjo = add i64 %s, %j
  %s1o = add i64 %sjo, %ext
  %fho = fmul double %f, 0.998
  %f1o = fadd double %fho, 0.004
  %f2o = fadd double %f1o, %fi
  %accso = add i64 %acc, %s1o
  %dacso = fadd double %dacc, %f2o
  %c0 = call i32 (ptr, ...) @printf(ptr @.normal, i32 %i, i64 %s1o, double %f2o, i64 %accso, double %dacso)
  br label %cont
lpad:
  %p = landingpad { ptr, i32 } catch ptr @ti.A
  %x = extractvalue { ptr, i32 } %p, 0
  %obj = call ptr @__cxa_begin_catch(ptr %x)
  %v = load i32, ptr %obj
  %sjl = add i64 %s, %j
  %s1l = add i64 %sjl, %ext
  %fhl = fmul double %f, 0.998
  %f1l = fadd double %fhl, 0.004
  %f2l = fadd double %f1l, %fi
  %accsl = add i64 %acc, %s1l
  %dacsl = fadd double %dacc, %f2l
  %acci = add i64 %accsl, 1
  %c1 = call i32 (ptr, ...) @printf(ptr @.caught, i32 %v, i64 %s1l, double %f2l, i64 %acci, double %dacsl)
  call void @__cxa_end_catch()
  br label %cont
cont:
  %acc2 = phi i64 [ %accso, %ok ], [ %acci, %lpad ]
  %dacc2 = phi double [ %dacso, %ok ], [ %dacsl, %lpad ]
  %i1 = add i32 %i, 1
  %done = icmp sge i32 %i1, 4
  br i1 %done, label %out, label %outer
out:
  %c2 = call i32 (ptr, ...) @printf(ptr @.end, i64 %acc2, double %dacc2)
  ret i32 0
}

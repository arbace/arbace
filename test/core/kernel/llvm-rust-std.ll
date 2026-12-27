; A small Rust std for the fixtures of BACKEND-PILOT.md §26 (Arbace's own IR): what rsi's synthetic programs of the committed IR
; pack (test/rust/ir/synthetic.tar.xz, rustc 1.99.1's IR of test/rust/synthetic/NAME.rs) call of std and core, for a link with
; musl and arbace/cpp/rt/eh.c.ae's layer alone, no lowered std. It is linked beside the program as a unit of its own:
; - lang_start_internal calls main's closure through its vtable (its sixth word, Fn::call) and catches a panic, status 101;
; - _print writes a fmt::Arguments: a static string (the arguments' word odd, its length above that bit), or a template (a byte
;   under 0x80 the length of the literal after it, 0xC0 the next argument by its Display, 0 the end);
; - a panic writes its message on the standard error and raises an exception of Rust's class by _Unwind_RaiseException, the
;   layer's pending flag, so that every landing pad of the program runs as it unwinds;
; - the default hook's backtrace, the panic count and thread names are left out;
; - Display of i32 and u64 as decimal; what the programs name and never call (other integers' Display, LowerHex, UpperHex)
;   ends the program with status 99.
; The runs are held to rustc's own (test/rust/ref-rustc-1.99.1.edn: the status and the standard output); the message on the
; standard error is this file's, not std's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

@ue = internal global [64 x i8] zeroinitializer, align 16
@d32 = private constant [3 x i8] c"%d\00"
@u64 = private constant [4 x i8] c"%lu\00"
@msg = private constant [31 x i8] c"thread 'main' panicked: %.*s \0A\00"
@unr = private constant [32 x i8] c"rust-std: a function not built\0A\00"
@m.unwrap = private constant [43 x i8] c"called `Option::unwrap()` on a `None` value"
@m.bounds = private constant [19 x i8] c"index out of bounds"
@m.fmt = private constant [19 x i8] c"a formatted message"
@m.div_by_zero = private constant [25 x i8] c"attempt to divide by zero"
@m.add_overflow = private constant [28 x i8] c"attempt to add with overflow"
@m.div_overflow = private constant [31 x i8] c"attempt to divide with overflow"
@m.mul_overflow = private constant [33 x i8] c"attempt to multiply with overflow"
@m.neg_overflow = private constant [31 x i8] c"attempt to negate with overflow"
@m.shr_overflow = private constant [36 x i8] c"attempt to shift right with overflow"
@m.sub_overflow = private constant [33 x i8] c"attempt to subtract with overflow"
@m.pow = private constant [33 x i8] c"attempt to multiply with overflow"

declare i64 @write(i32, ptr, i64) nounwind
declare i32 @dprintf(i32, ptr, ...) nounwind
declare void @exit(i32) nounwind
declare void @abort() nounwind
declare i32 @_Unwind_RaiseException(ptr)
declare i32 @__gxx_personality_v0(...)

define i32 @rust_eh_personality(i32 %a, i32 %b, i64 %c, ptr %d, ptr %e) {
  ret i32 0
}

define internal void @cx_unreached() nounwind {
  %n = call i32 (i32, ptr, ...) @dprintf(i32 2, ptr @unr)
  call void @exit(i32 99)
  unreachable
}

; the layer's names for an exception that leaves main (a Rust one never does: lang_start_internal takes every panic)
define ptr @__cxa_begin_catch(ptr %o) nounwind {
  call void @cx_unreached()
  unreachable
}

define void @_ZSt9terminatev() nounwind {
  call void @cx_unreached()
  unreachable
}

define internal void @panic(ptr %s, i64 %n) {
  %n32 = trunc i64 %n to i32
  %w = call i32 (i32, ptr, ...) @dprintf(i32 2, ptr @msg, i32 %n32, ptr %s)
  ; Rust's class, MOZ\0RUST (panic_unwind's rust_exception_class)
  store i64 5570770221508416340, ptr @ue
  %r = call i32 @_Unwind_RaiseException(ptr @ue)
  call void @abort()
  unreachable
}

; Its personality is C++'s: the layer's _Unwind_RaiseException looks for a taker before it raises the flag (eh-search-1224), over the
; scopes that arbace.cpp.lower/eh-scopes writes for functions of that personality alone. With Rust's nothing took the exception and
; the raise returned to @panic, which aborts: 134 in place of 101 (native-101-1227).
define i64 @_RNvNtCsddYV2PBJW9h_3std2rt19lang_start_internal(ptr %main, ptr %vt, i64 %argc, ptr %argv, i8 %sigpipe) personality ptr @__gxx_personality_v0 {
entry:
  %slot = getelementptr i8, ptr %vt, i64 40
  %f = load ptr, ptr %slot
  %r = invoke i32 %f(ptr %main) to label %ok unwind label %caught
ok:
  %st = sext i32 %r to i64
  ret i64 %st
caught:
  %lp = landingpad { ptr, i32 }
          catch ptr null
  ret i64 101
}

define void @_RNvNtNtCsddYV2PBJW9h_3std2io5stdio6__print(ptr %t, ptr %args) {
entry:
  %a = ptrtoint ptr %args to i64
  %odd = and i64 %a, 1
  %isstr = icmp ne i64 %odd, 0
  br i1 %isstr, label %str, label %loop
str:
  %len = lshr i64 %a, 1
  %w = call i64 @write(i32 1, ptr %t, i64 %len)
  ret void
loop:
  %p = phi ptr [ %t, %entry ], [ %p2, %lit ], [ %p3, %arg ]
  %i = phi i64 [ 0, %entry ], [ %i, %lit ], [ %i2, %arg ]
  %b = load i8, ptr %p
  %q = getelementptr i8, ptr %p, i64 1
  switch i8 %b, label %lit [ i8 0, label %done
                             i8 -64, label %arg ]
lit:
  %l = zext i8 %b to i64
  %w2 = call i64 @write(i32 1, ptr %q, i64 %l)
  %p2 = getelementptr i8, ptr %q, i64 %l
  br label %loop
arg:
  %vp = getelementptr { ptr, ptr }, ptr %args, i64 %i, i32 0
  %fp = getelementptr { ptr, ptr }, ptr %args, i64 %i, i32 1
  %v = load ptr, ptr %vp
  %f = load ptr, ptr %fp
  %e = call zeroext i1 %f(ptr %v, ptr null)
  %i2 = add i64 %i, 1
  %p3 = getelementptr i8, ptr %q, i64 0
  br label %loop
done:
  ret void
}

define zeroext i1 @_RNvMsa_NtCsl10jNU3mE6R_4core3fmtNtB5_9Formatter15debug_lower_hex(ptr %a0) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvMsa_NtCsl10jNU3mE6R_4core3fmtNtB5_9Formatter15debug_upper_hex(ptr %a0) {
  call void @cx_unreached()
  unreachable
}

define void @_RNvNtCsddYV2PBJW9h_3std7process4exit(i32 %a0) {
  call void @exit(i32 %a0)
  unreachable
}

define void @_RNvNtCsddYV2PBJW9h_3std7process5abort() {
  call void @abort()
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core6option13unwrap_failed(ptr %a0) {
  call void @panic(ptr @m.unwrap, i64 43)
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core9panicking16panic_in_cleanup() {
  call void @cx_unreached()
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core9panicking18panic_bounds_check(i64 %a0, i64 %a1, ptr %a2) {
  call void @panic(ptr @m.bounds, i64 19)
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core9panicking18panic_nounwind_fmt(ptr %a0, ptr %a1, i1 %a2, ptr %a3) {
  call void @cx_unreached()
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core9panicking19panic_cannot_unwind() {
  call void @cx_unreached()
  unreachable
}

define void @_RNvNtCsl10jNU3mE6R_4core9panicking9panic_fmt(ptr %a0, ptr %a1, ptr %a2) {
  call void @panic(ptr @m.fmt, i64 19)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const23panic_const_div_by_zero(ptr %a0) {
  call void @panic(ptr @m.div_by_zero, i64 25)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_add_overflow(ptr %a0) {
  call void @panic(ptr @m.add_overflow, i64 28)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_div_overflow(ptr %a0) {
  call void @panic(ptr @m.div_overflow, i64 31)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_mul_overflow(ptr %a0) {
  call void @panic(ptr @m.mul_overflow, i64 33)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_neg_overflow(ptr %a0) {
  call void @panic(ptr @m.neg_overflow, i64 31)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_shr_overflow(ptr %a0) {
  call void @panic(ptr @m.shr_overflow, i64 36)
  unreachable
}

define void @_RNvNtNtCsl10jNU3mE6R_4core9panicking11panic_const24panic_const_sub_overflow(ptr %a0) {
  call void @panic(ptr @m.sub_overflow, i64 33)
  unreachable
}

define void @_RNvNtNtNtCsl10jNU3mE6R_4core3num3imp14overflow_panic3pow(ptr %a0) {
  call void @panic(ptr @m.pow, i64 33)
  unreachable
}

define void @_RNvNtNtNtCsl10jNU3mE6R_4core3num3imp9int_log1030panic_for_nonpositive_argument(ptr %a0) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXNtNtCsl10jNU3mE6R_4core3fmt3numoNtB4_7Display3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXs9_NtNtNtCsl10jNU3mE6R_4core3fmt3num3implNtB9_7Display3fmt(ptr %a0, ptr %a1) {
  %v = load i32, ptr %a0
  %w = call i32 (i32, ptr, ...) @dprintf(i32 1, ptr @d32, i32 %v)
  ret i1 false
}

define zeroext i1 @_RNvXsC_NtNtCsl10jNU3mE6R_4core3fmt3numyNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsD_NtNtCsl10jNU3mE6R_4core3fmt3numxNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsE_NtNtCsl10jNU3mE6R_4core3fmt3numyNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsF_NtNtCsl10jNU3mE6R_4core3fmt3numxNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsK_NtNtCsl10jNU3mE6R_4core3fmt3numoNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsL_NtNtCsl10jNU3mE6R_4core3fmt3numnNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsM_NtNtCsl10jNU3mE6R_4core3fmt3numoNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsN_NtNtCsl10jNU3mE6R_4core3fmt3numnNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXs_NtNtCsl10jNU3mE6R_4core3fmt3numnNtB6_7Display3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXs_NtNtNtCsl10jNU3mE6R_4core3fmt3num3impaNtB8_7Display3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsd_NtNtNtCsl10jNU3mE6R_4core3fmt3num3impyNtB9_7Display3fmt(ptr %a0, ptr %a1) {
  %v = load i64, ptr %a0
  %w = call i32 (i32, ptr, ...) @dprintf(i32 1, ptr @u64, i64 %v)
  ret i1 false
}

define zeroext i1 @_RNvXse_NtNtNtCsl10jNU3mE6R_4core3fmt3num3impxNtB9_7Display3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsf_NtNtCsl10jNU3mE6R_4core3fmt3numaNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsh_NtCsl10jNU3mE6R_4core3fmteNtB5_5Debug3fmt(ptr %a0, i64 %a1, ptr %a2) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsh_NtNtCsl10jNU3mE6R_4core3fmt3numaNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsv_NtNtCsl10jNU3mE6R_4core3fmt3numlNtB7_8LowerHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

define zeroext i1 @_RNvXsx_NtNtCsl10jNU3mE6R_4core3fmt3numlNtB7_8UpperHex3fmt(ptr %a0, ptr %a1) {
  call void @cx_unreached()
  unreachable
}

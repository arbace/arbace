// rust-cfg-1224: what `cfg` answers to a program (arbace.rust.front.cfg). A name that a cfg leaves out is E0425; the codes and the lines are
// rustc 1.99.1's (`dup-check --rustc`: the stable compiler's, RUSTC_BOOTSTRAP=1 for a program of a #![feature]).
//# cfg-on
// rf: bodies
// rf: lines
#![allow(warnings)]
fn on() {}
#[cfg(not(target_feature = "sse2"))] fn on() {}
#[cfg(not(target_feature = "sse"))] fn on() {}
#[cfg(not(target_feature = "fxsr"))] fn on() {}
#[cfg(not(target_has_atomic = "8"))] fn on() {}
#[cfg(not(target_has_atomic = "ptr"))] fn on() {}
#[cfg(not(target_abi = ""))] fn on() {}
#[cfg(not(target_has_atomic_primitive_alignment = "64"))] fn on() {}
#[cfg(not(panic = "unwind"))] fn on() {}
#[cfg(not(debug_assertions))] fn on() {}
#[cfg(not(unix))] fn on() {}
fn main() { on(); }
//# cfg-off
// rf: bodies
// rf: lines
#![allow(warnings)]
fn off() {}
#[cfg(target_feature = "sse3")] fn off() {}
#[cfg(target_feature = "x87")] fn off() {}
#[cfg(target_has_atomic)] fn off() {}
#[cfg(target_has_atomic = "128")] fn off() {}
#[cfg(target_vendor = "apple")] fn off() {}
#[cfg(target_os)] fn off() {}
#[cfg(panic = "abort")] fn off() {}
#[cfg(windows)] fn off() {}
#[cfg(test)] fn off() {}
#[cfg(miri)] fn off() {}
fn main() { off(); }
//# cfg-left-out
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(not(target_feature = "sse2"))] fn f() {}
fn main() { f(); } //~ E0425
//# cfg-macro
// rf: bodies
// rf: lines
#![allow(warnings)]
const A: [u8; 1] = [0; cfg!(target_feature = "sse2") as usize];
const B: [u8; 0] = [0; cfg!(target_has_atomic) as usize];
fn main() {}
//# cfg-gated-item
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(ub_checks)] fn f() {} //~ E0658
fn main() {}
//# cfg-gated-value
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let a = cfg!(target_has_atomic_load_store = "8"); } //~ E0658
//# cfg-gated-inner
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg_attr(any(unix, overflow_checks), inline)] fn f() {} //~ E0658
fn main() {}
//# cfg-with-feature
// rf: bodies
// rf: lines
// rf: overflow-checks
#![allow(warnings)]
#![feature(cfg_overflow_checks, cfg_ub_checks, cfg_target_has_atomic)]
#[cfg(all(overflow_checks, ub_checks, target_has_atomic_load_store = "8", target_has_atomic, target_feature = "x87"))] fn f() {}
fn main() { f(); }
//# cfg-other-feature
// rf: bodies
// rf: lines
#![allow(warnings)]
#![feature(cfg_ub_checks)]
#[cfg(ub_checks)] fn f() {}
#[cfg(overflow_checks)] fn g() {} //~ E0658
fn main() { f(); }
//# cfg-no-overflow-checks
// rf: bodies
// rf: lines
#![allow(warnings)]
#![feature(cfg_overflow_checks)]
#[cfg(overflow_checks)] fn f() { nosuch() }
fn main() {}
//# cfg-feature-by-cfg-attr
// rf: bodies
// rf: lines
#![allow(warnings)]
#![cfg_attr(all(), feature(cfg_ub_checks))]
#[cfg(ub_checks)] fn f() {}
fn main() { f(); }
//# cfg-feature-not-given
// rf: bodies
// rf: lines
#![allow(warnings)]
#![cfg_attr(windows, feature(cfg_ub_checks))]
#[cfg(ub_checks)] fn f() {} //~ E0658
fn main() {}
//# cfg-gated-in-macro
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! m { () => {
 cfg!(ub_checks) //~ E0658
} }
fn main() { let x = m!(); }
//# cfg-gated-by-macro
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! m { ($p:meta) => { #[cfg($p)] fn f() {} } }
m!(ub_checks); //~ E0658
fn main() {}
//# cfg-std-macros
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { debug_assert!(true); assert_eq!(1, 1); println!("{}", 1); thread_local!(static A: u8 = 1); }
//# cfg-attr-layout
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg_attr(all(), repr(align(16)))] struct A(u8);
#[cfg_attr(unix, repr(C))] struct B(u8, u32, u8);
#[cfg_attr(unix, repr(packed))] struct C(u8, u32);
#[cfg_attr(unix, cfg_attr(unix, repr(packed(2)), derive(Clone)))] struct D(u8, u32);
#[cfg_attr(windows, repr(align(64)))] struct E(u8);
#[cfg_attr(all(), repr(C, u8))] enum F { A(u32), B }
const S: ([u8; 16], [u8; 12], [u8; 5], [u8; 6], [u8; 1], [u8; 8]) = ([0; size_of::<A>()], [0; size_of::<B>()], [0; size_of::<C>()], [0; size_of::<D>()], [0; size_of::<E>()], [0; size_of::<F>()]);
fn main() { S; }
//# cfg-attr-cut-out
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg_attr(unix, cfg(windows))] fn f() { nosuch() } #[cfg_attr(unix, cfg_attr(unix, cfg(windows)))] fn g() { nosuch() } #[cfg_attr(unix, cfg_attr(windows, cfg(windows)))] fn h() {}
fn main() { h(); }
//# cfg-escape
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(target_os = "lin\u{75}x")] fn f() {} #[cfg(not(target_os = r"linux"))] fn f() {}
fn main() { f(); }
//# cfg-crate-in
// rf: bodies
// rf: lines
#![allow(warnings)]
#![cfg(unix)]
fn main() { nosuch() } //~ E0425
//# cfg-bad-two
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(unix, windows)] fn f() {} //~ E0805
fn main() {}
//# cfg-bad-not-two
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(not(unix, windows))] fn f() {} //~ E0805
fn main() {}
//# cfg-bad-not-none
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(not())] fn f() {} //~ E0805
fn main() {}
//# cfg-bad-none
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg()] fn f() {} //~ E0805
fn main() {}
//# cfg-bad-bare
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-literal
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg("unix")] fn f() {} //~ E0565
fn main() {}
//# cfg-bad-list
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(foo(bar))] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-number
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(target_os = 1)] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-name-value
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(unix = linux)] fn f() {} //~ codeless
fn main() {}
//# cfg-bad-equals
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg = "unix"] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-path
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(a::b)] fn f() {} //~ E0565
fn main() {}
//# cfg-bad-byte-string
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(target_os = b"linux")] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-attr-alone
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg_attr(unix)] fn f() {} //~ codeless
fn main() {}
//# cfg-bad-attr-none
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg_attr()] fn f() {} //~ E0539
fn main() {}
//# cfg-bad-version
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(version("1.50"))] fn f() {} //~ E0658
fn main() {}
//# cfg-bad-target
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(target(os = "linux"))] fn f() {} //~ E0658
fn main() {}
//# cfg-bad-nested
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg(any(unix, all(windows, not("x"))))] fn f() {} //~ E0565
fn main() {}
//# cfg-bad-brackets
// rf: bodies
// rf: lines
#![allow(warnings)]
#[cfg[unix]] fn f() {} //~ codeless
fn main() {}
//# cfg-bad-crate-type
// rf: bodies
// rf: lines
#![allow(warnings)]
#![cfg_attr(unix, crate_type = "bin")] //~ codeless
fn main() {}
//# cfg-bad-macro-none
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { cfg!(); } //~ codeless
//# cfg-bad-macro-two
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { cfg!(unix, windows); } //~ codeless
//# cfg-bad-macro-list
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { cfg!(foo(bar)); } //~ E0539
//# cfg-expression
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let x = #[cfg(windows)] 1; } //~ E0658 codeless
//# cfg-expression-if
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { if #[cfg(unix)] true {} } //~ E0658
//# cfg-expression-attribute
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let c = 1 + #[allow(unused)] 2; } //~ E0658
//# cfg-expression-feature
// rf: bodies
// rf: lines
#![allow(warnings)]
#![feature(stmt_expr_attributes)]
fn main() { let c = 1 + #[cfg(unix)] 2; if #[allow(unused)] true {} }
//# cfg-expression-places
// rf: bodies
// rf: lines
#![allow(warnings)]
fn g(a: u8, b: u8) {} struct S { a: u8 }
fn main() { let e = [#[cfg(windows)] 1, #[cfg(unix)] 2, 3]; g(#[cfg(unix)] 1, 2); let s = S { #[cfg(unix)] a: 1 }; #[allow(unused)] { 1; } #[cfg(windows)] { nosuch(); }
  let ab = { #[allow(unused)] g(1, 1) }; let v = vec![#[cfg(windows)] 1, 2]; match 1 { #[cfg(windows)] 2 => {} _ => {} } }

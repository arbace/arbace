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

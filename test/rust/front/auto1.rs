// queue 600k: the auto traits' unit cases (test/rust/front/auto_test.ae, `bin/rust-front auto-test`): the parameters of `goals`
// are the types whose Send, Sync, Unpin and UnwindSafe typeck's holds? answers, against rustc 1.99.1's answers (the host's review
// of 600e-76, 2026-12-06: `&mut T: Send`, the coinductive cycle through Arc's impl, a crate's own negative impl); and the
// coercion kind of a mutable raw pointer made const (the host's second review: `*mut dyn Tr` to `*const dyn Tr` is Unsize in
// rustc's built MIR, a slice's and a sized pointee's MutToConstPointer); then queue 600l's cases of the host's review batch A
// (each probed against rustc 1.99.1's built MIR, its executables' symbols and exit statuses).
#![feature(negative_impls)]
use std::cell::Cell;
use std::marker::{PhantomData, PhantomPinned};
use std::rc::Rc;
use std::sync::{Arc, Mutex};

struct Node { next: Option<Box<Node>> }
struct Bad { next: Option<Box<Bad>>, p: Rc<u8> }
struct ANode { next: Option<Arc<ANode>> }
struct Loc(u8);
impl !Send for Loc {}
struct Plain(u8);
struct Raw(*const u8);
struct RawSend(*const u8);
unsafe impl Send for RawSend {}

#[allow(unused)]
fn goals(
    a: &mut u8, b: &mut Vec<u8>, c: &mut Cell<u8>, d: Mutex<&mut u8>, e: (u8, &mut u8), f: [&mut u8; 2],
    g: Node, h: Bad, i: ANode,
    j: &Cell<u8>, k: Cell<u8>, l: *const u8, m: *mut u8, n: PhantomData<*const u8>, o: Rc<u8>, p: Box<u8>, q: Arc<u8>,
    r: &u8, s: PhantomPinned, t: Loc, u: Plain, v: Raw, w: RawSend,
) {}

trait Dy { fn f(&self) -> u8; }
fn m2c(p: *mut dyn Dy) -> *const dyn Dy { p }
fn m2c_slice(p: *mut [u8]) -> *const [u8] { p }
fn m2c_sized(p: *mut u8) -> *const u8 { p }

// A1: a thin raw pointer cast to a raw pointer to a trait object: the coercion's Unsize (AsCast), then the PtrToPtr cast
impl Dy for u8 { fn f(&self) -> u8 { *self } }
fn castm(p: *mut u8) -> *mut dyn Dy { p as *mut dyn Dy }
fn castc(p: *const u8) -> *const dyn Dy { p as *const dyn Dy }
fn castmc(p: *mut u8) -> *const dyn Dy { p as *const dyn Dy }

fn main() {}

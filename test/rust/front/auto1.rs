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

// A2: the object answers a call only at its supertraits' own arguments: `<dyn Foo as Bar<i32>>::m` is the blanket impl's (rustc:
// `call_i32(&S)` is 32), `Bar<u32>`'s the vtable's; with two supertraits of one trait, the second's method has its own slot
trait Bar<T> { fn m(&self) -> u8; }
impl<T: ?Sized> Bar<i32> for T { fn m(&self) -> u8 { 32 } }
trait Foo: Bar<u32> {}
struct S;
impl Bar<u32> for S { fn m(&self) -> u8 { 1 } }
impl Foo for S {}
fn call_i32(d: &dyn Foo) -> u8 { <dyn Foo as Bar<i32>>::m(d) }
fn call_u32(d: &dyn Foo) -> u8 { <dyn Foo as Bar<u32>>::m(d) }
trait Baz<T> { fn z(&self) -> u8; }
trait Two: Baz<i8> + Baz<u8> {}
impl Baz<i8> for S { fn z(&self) -> u8 { 2 } }
impl Baz<u8> for S { fn z(&self) -> u8 { 3 } }
impl Two for S {}
fn two_i8(d: &dyn Two) -> u8 { <dyn Two as Baz<i8>>::z(d) }
fn two_u8(d: &dyn Two) -> u8 { <dyn Two as Baz<u8>>::z(d) }

// A3: a trait object's method as a function pointer (resolve_for_fn_ptr): an impl for the dyn type's item, the principal's
// method's virtual ReifyShim
trait Other { fn g(&self) -> u8; }
impl<'a> Other for dyn Dy + 'a { fn g(&self) -> u8 { 7 } }
fn fn_ptrs(d: &'static (dyn Dy + 'static)) -> u8 {
    let fp: fn(&'static (dyn Dy + 'static)) -> u8 = <dyn Dy as Other>::g;
    let fv: fn(&'static (dyn Dy + 'static)) -> u8 = <dyn Dy as Dy>::f;
    fp(d) + fv(d)
}

// A4: `L: OpAssign<R>` registered when L has variables too: W's argument inferred by the one impl at R = u8 (rustc: `_1: W<u16>`)
struct W<T>(T);
impl std::ops::AddAssign<u8> for W<u16> { fn add_assign(&mut self, r: u8) { self.0 += r as u16; } }
impl std::ops::AddAssign<u16> for W<u32> { fn add_assign(&mut self, r: u16) { self.0 += r as u32; } }
fn op_assign_lv() -> usize { let mut w = W(Default::default()); w += 1u8; std::mem::size_of_val(&w) }

// A5: the unsizing's `T: Unsize<dyn Dy>` obligations infer the pointee's variables (Vec<u8> by the one impl), behind a raw
// pointer, a reference and a Box; a trait object's upcast to the same principal at `_` takes its arguments
impl Dy for Vec<u8> { fn f(&self) -> u8 { self.len() as u8 } }
fn unsize_ptr() -> *mut dyn Dy { let b = Box::into_raw(Box::new(Vec::new())); let p: *mut dyn Dy = b; p }
fn unsize_ref() -> u8 { let v = Vec::new(); let r: &dyn Dy = &v; r.f() }
fn unsize_box() -> u8 { let b: Box<dyn Dy> = Box::new(Vec::new()); b.f() }
fn unsize_dyn(d: &dyn Bar<u32>) -> usize { let e: &dyn Bar<_> = d; std::mem::size_of_val(e) }

fn main() {}

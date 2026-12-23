// rust-refuse-1223: a static whose type is not Sync (E0277), and what is; rustc 1.99.1's answers
//# s01_cell
use std::cell::Cell; static S: Cell<u8> = Cell::new(1); fn main() { } //~ E0277
//# s02_refcell
use std::cell::RefCell; static S: RefCell<u8> = RefCell::new(1); fn main() { } //~ E0277
//# s03_ptr
static S: *const u8 = std::ptr::null(); fn main() { } //~ E0277
//# s04_mut_ptr
static S: *mut u8 = std::ptr::null_mut(); fn main() { } //~ E0277
//# s05_rc
use std::rc::Rc; static S: Option<Rc<u8>> = None; fn main() { } //~ E0277
//# s06_struct_ptr
struct P { a: u8, p: *const u8 } static S: P = P { a: 1, p: std::ptr::null() }; fn main() { } //~ E0277
//# s07_struct_nested
struct Q(*mut u8); struct P { a: u8, p: [Q; 2] } static S: P = P { a: 1, p: [Q(std::ptr::null_mut()), Q(std::ptr::null_mut())] }; fn main() { } //~ E0277
//# s08_unsafecell
use std::cell::UnsafeCell; static S: UnsafeCell<u8> = UnsafeCell::new(1); fn main() { } //~ E0277
//# s09_static_mut
use std::cell::Cell; static mut S: Cell<u8> = Cell::new(1); static mut P: *const u8 = std::ptr::null(); fn main() { }
//# s10_thread_local
use std::cell::{Cell, RefCell}; thread_local! { static S: Cell<u8> = Cell::new(1); static R: RefCell<Vec<u8>> = const { RefCell::new(Vec::new()) }; } fn main() { S.with(|s| s.set(2)); }
//# s11_impl_sync
struct P(*const u8); unsafe impl Sync for P {} static S: P = P(std::ptr::null()); fn main() { }
//# s12_impl_sync_generic
use std::cell::UnsafeCell; struct L<T>(UnsafeCell<T>); unsafe impl<T: Send> Sync for L<T> {} static S: L<u8> = L(UnsafeCell::new(1)); fn main() { }
//# s13_impl_sync_generic_not
use std::cell::UnsafeCell; struct L<T>(UnsafeCell<T>); unsafe impl<T: Send> Sync for L<T> {} static S: L<*const u8> = L(UnsafeCell::new(std::ptr::null())); fn main() { } //~ E0277
//# s14_atomics
use std::sync::atomic::*; static S: AtomicPtr<u8> = AtomicPtr::new(std::ptr::null_mut()); static T: AtomicU8 = AtomicU8::new(1); fn main() { }
//# s15_mutex
use std::sync::*; use std::collections::*; static S: Mutex<Vec<String>> = Mutex::new(Vec::new()); static T: OnceLock<HashMap<String, Vec<Box<u8>>>> = OnceLock::new(); static U: RwLock<Option<Box<dyn Fn(u8) -> u8 + Send + Sync>>> = RwLock::new(None); fn main() { }
//# s16_mutex_rc
use std::sync::*; use std::rc::Rc; static S: Mutex<Option<Rc<u8>>> = Mutex::new(None); fn main() { } //~ E0277
//# s17_mutex_ptr
use std::sync::*; static S: Mutex<*const u8> = Mutex::new(std::ptr::null()); fn main() { } //~ E0277
//# s18_lazylock
use std::sync::*; use std::cell::*; static S: LazyLock<Vec<u8>> = LazyLock::new(|| vec![1]); static T: LazyLock<Mutex<Cell<u8>>> = LazyLock::new(|| Mutex::new(Cell::new(1))); fn main() { }
//# s19_lazylock_cell
use std::sync::*; use std::cell::*; static T: LazyLock<Cell<u8>> = LazyLock::new(|| Cell::new(1)); fn main() { } //~ E0277
//# s20_fnptr
static F: fn(*const u8) -> *mut u8 = f; fn f(p: *const u8) -> *mut u8 { p as *mut u8 } static G: Option<unsafe extern "C" fn(*const u8)> = None; fn main() { }
//# s21_dyn
trait T { fn f(&self) {} } struct A; impl T for A {} static S: &dyn T = &A; fn main() { } //~ E0277
//# s22_dyn_sync
trait T { fn f(&self) {} } struct A; impl T for A {} static S: &(dyn T + Sync) = &A; fn main() { }
//# s23_dyn_super
trait T: Sync { fn f(&self) {} } struct A; impl T for A {} static S: &dyn T = &A; fn main() { }
//# s24_dyn_super_where
trait T where Self: Sync { fn f(&self) {} } struct A; impl T for A {} static S: &dyn T = &A; fn main() { }
//# s25_dyn_super_super
trait U: Send + Sync {} trait V: U {} trait T: V { fn f(&self) {} } struct A; impl U for A {} impl V for A {} impl T for A {} static S: &[&dyn T] = &[&A]; fn main() { }
//# s26_strs
static S: &str = "a"; static T: &[&str] = &["a"]; static U: [&'static [u8]; 1] = [b"a"]; static V: (u8, char, f64, ()) = (1, 'a', 1.0, ()); fn main() { }
//# s27_phantom
use std::marker::PhantomData; struct P(PhantomData<*const u8>); static S: P = P(PhantomData); fn main() { } //~ E0277
//# s28_phantom_ok
use std::marker::PhantomData; struct P(PhantomData<Box<u8>>); static S: P = P(PhantomData); fn main() { }
//# s29_nonnull
use std::ptr::NonNull; static S: NonNull<u8> = NonNull::dangling(); fn main() { } //~ E0277
//# s30_ref_cell
use std::cell::Cell; struct W(Cell<u8>); unsafe impl Sync for W {} static S: W = W(Cell::new(1)); static T: &W = &S; static U: &[&W] = &[&S]; fn main() { }
//# s31_ref_to_ptr
static A: u8 = 1; static S: &*const u8 = &std::ptr::null(); fn main() { } //~ E0277
//# s32_in_fn
fn main() { static S: *const u8 = std::ptr::null(); } //~ E0277
//# s33_in_mod
mod m { use std::cell::Cell; pub static S: Cell<u8> = Cell::new(1); pub fn f() { static T: Cell<i8> = Cell::new(1); } } fn main() { } //~ E0277 E0277
//# s34_const_ok
use std::cell::Cell; const S: Cell<u8> = Cell::new(1); const P: *const u8 = std::ptr::null(); fn main() { }
//# s35_enum
enum E { A, B(*const u8) } static S: E = E::A; fn main() { } //~ E0277
//# s36_union
union E { a: u8, b: *const u8 } static S: E = E { a: 1 }; fn main() { } //~ E0277
//# s37_alias
type C = std::cell::Cell<u8>; static S: C = C::new(1); fn main() { } //~ E0277
//# s38_extern
unsafe extern "C" { static environ: *const *const u8; } fn main() { }
//# s39_neg
#![feature(negative_impls)]
struct A; impl !Sync for A {} static S: A = A; fn main() { } //~ E0277
//# s40_usize
struct P(usize); static S: P = P(1); static T: [P; 3] = [P(1), P(2), P(3)]; fn main() { }
//# s41_two
use std::cell::Cell; static S: Cell<u8> = Cell::new(1); static T: Cell<u16> = Cell::new(1); fn main() { } //~ E0277 E0277
//# s42_macro
macro_rules! st { ($n:ident, $t:ty, $e:expr) => { static $n: $t = $e; } } st!(S, *const u8, std::ptr::null()); fn main() { } //~ E0277
//# s43_macro_body
macro_rules! st { ($n:ident) => { static $n: *const u8 = std::ptr::null(); } } st!(S); fn main() { } //~ E0277
//# s44_deep
use std::sync::*; struct R { a: Mutex<Option<Box<R>>>, b: Vec<R> } static S: R = R { a: Mutex::new(None), b: Vec::new() }; fn main() { }
//# s45_deep_nest
use std::sync::*; use std::collections::*; static S: Mutex<Vec<Arc<Mutex<Vec<Box<HashMap<u8, Vec<Arc<Mutex<Vec<Box<BTreeMap<u8, Arc<RwLock<Vec<Box<String>>>>>>>>>>>>>>>>> = Mutex::new(Vec::new()); fn main() { }
//# s47_std_misc
use std::sync::*; use std::sync::atomic::*; use std::time::*; use std::num::*; use std::thread::*; use std::ops::*; use std::cmp::Reverse; static A: Once = Once::new(); static B: Condvar = Condvar::new(); static C: Barrier = Barrier::new(2); static D: Duration = Duration::from_secs(1); static E: Option<Instant> = None; static F: NonZeroU8 = NonZeroU8::MIN; static G: Option<ThreadId> = None; static H: Range<u8> = 0..1; static I: Wrapping<u8> = Wrapping(1); static J: Reverse<u8> = Reverse(1); static K: Option<JoinHandle<()>> = None; static L: Weak<u8> = Weak::new(); fn main() { }
//# s48_std_misc2
use std::path::*; use std::ffi::*; use std::io::*; use std::fs::*; use std::net::*; use std::process::*; use std::collections::*; static A: Option<PathBuf> = None; static B: Option<OsString> = None; static C: &CStr = c"a"; static D: Option<File> = None; static E: Option<TcpStream> = None; static F: Option<Child> = None; static G: Option<Stdout> = None; static H: BTreeMap<u8, u8> = BTreeMap::new(); static I: VecDeque<u8> = VecDeque::new(); static J: LinkedList<u8> = LinkedList::new(); static K: BinaryHeap<u8> = BinaryHeap::new(); static L: BTreeSet<u8> = BTreeSet::new(); static M: IpAddr = IpAddr::V4(Ipv4Addr::LOCALHOST); static N: Option<Error> = None; fn main() { }
//# s49_mpsc
use std::sync::mpsc::*; static A: Option<Sender<u8>> = None; static B: Option<SyncSender<u8>> = None; fn main() { }
//# s50_mpsc_not
use std::sync::mpsc::*; static A: Option<Receiver<u8>> = None; fn main() { } //~ E0277
//# s51_args
static A: Option<std::env::Args> = None; fn main() { } //~ E0277
//# s52_guard
use std::sync::*; static A: Option<MutexGuard<'static, u8>> = None; fn main() { }
//# s53_guard_not
use std::sync::*; use std::cell::Cell; static A: Option<MutexGuard<'static, Cell<u8>>> = None; fn main() { } //~ E0277
//# s54_pin_box
use std::pin::Pin; static A: Option<Pin<Box<u8>>> = None; static B: Option<Pin<Box<dyn Fn() + Sync>>> = None; fn main() { }
//# s55_box_dyn_not
static B: Option<Box<dyn Fn()>> = None; fn main() { } //~ E0277
//# s57_rawwaker
use std::task::*; static V: RawWakerVTable = RawWakerVTable::new(|p| RawWaker::new(p, &V), |_| {}, |_| {}, |_| {}); fn main() { }
//# s58_layout
static V: std::alloc::Layout = std::alloc::Layout::new::<u8>(); static T: std::any::TypeId = std::any::TypeId::of::<u8>(); static L: &std::panic::Location = std::panic::Location::caller(); fn main() { }
//# s59_iter
static V: Option<std::slice::Iter<'static, u8>> = None; static W: Option<std::vec::IntoIter<u8>> = None; static X: Option<std::str::Chars<'static>> = None; static Y: Option<std::collections::hash_map::Iter<'static, u8, u8>> = None; fn main() { }
//# s60_iter_cell
static V: Option<std::slice::Iter<'static, std::cell::Cell<u8>>> = None; fn main() { } //~ E0277
//# s61_slice_itermut
static V: Option<std::slice::IterMut<'static, u8>> = None; fn main() { }
//# s62_error
static V: Option<Box<dyn std::error::Error + Send + Sync>> = None; static W: Option<std::fmt::Error> = None; fn main() { }
//# s63_error_not
static V: Option<Box<dyn std::error::Error>> = None; fn main() { } //~ E0277
//# s64_generic_assoc
trait Tr { type A; } impl Tr for u8 { type A = u16; } struct W<T: Tr>(T::A); static S: W<u8> = W(1); fn main() { }
//# s65_generic_assoc_not
trait Tr { type A; } impl Tr for u8 { type A = *const u8; } struct W<T: Tr>(T::A); static S: W<u8> = W(std::ptr::null()); fn main() { } //~ E0277
//# s66_assoc_ty
trait Tr { type A; } impl Tr for u8 { type A = std::cell::Cell<u8>; } static S: <u8 as Tr>::A = std::cell::Cell::new(1); fn main() { } //~ E0277
//# s67_repr_c
#[repr(C)] struct sigaction { h: Option<unsafe extern "C" fn(i32)>, f: u64, m: [u64; 2] } static S: sigaction = sigaction { h: None, f: 0, m: [0; 2] }; fn main() { }
//# s68_sync_wrap
#[repr(transparent)] struct SyncPtr<T>(T); unsafe impl<T> Sync for SyncPtr<T> {} static S: SyncPtr<[*const u8; 2]> = SyncPtr([std::ptr::null(); 2]); fn main() { }
//# s69_impl_specific
struct W<T>(T); unsafe impl Sync for W<*const u8> {} static S: W<*const u8> = W(std::ptr::null()); fn main() { }
//# s70_impl_specific_not
struct W<T>(T); unsafe impl Sync for W<*const u8> {} static S: W<*const u16> = W(std::ptr::null()); fn main() { } //~ E0277
//# s71_impl_specific_other
struct W<T>(T); unsafe impl Sync for W<*const u8> {} static S: W<u16> = W(1); fn main() { } //~ E0277
//# s72_impl_where
use std::cell::Cell; struct W<T>(Cell<T>); unsafe impl<T> Sync for W<T> where T: Copy + Send + 'static {} static S: W<u16> = W(Cell::new(1)); fn main() { }
//# s73_no_std_core
#![no_std]
#![no_main]
use core::cell::UnsafeCell; #[panic_handler] fn p(_: &core::panic::PanicInfo) -> ! { loop {} } struct G(UnsafeCell<[u8; 4]>); unsafe impl Sync for G {} static S: G = G(UnsafeCell::new([0; 4]));
//# s74_no_std_core_not
#![no_std]
#![no_main]
use core::cell::UnsafeCell; #[panic_handler] fn p(_: &core::panic::PanicInfo) -> ! { loop {} } struct G(UnsafeCell<[u8; 4]>); static S: G = G(UnsafeCell::new([0; 4])); //~ E0277
//# s75_sync_unsafe_cell
#![feature(sync_unsafe_cell)]
use std::cell::SyncUnsafeCell; static S: SyncUnsafeCell<u8> = SyncUnsafeCell::new(1); fn main() { }
//# s76_oncecell
use std::cell::OnceCell; static S: OnceCell<u8> = OnceCell::new(); fn main() { } //~ E0277
//# s77_manually
use std::mem::*; static S: ManuallyDrop<Vec<u8>> = ManuallyDrop::new(Vec::new()); static T: MaybeUninit<u8> = MaybeUninit::uninit(); fn main() { }
//# s78_manually_not
use std::mem::*; static T: MaybeUninit<*const u8> = MaybeUninit::uninit(); fn main() { } //~ E0277
//# s79_never_tuple
static T: (u8, Option<*mut ()>) = (1, None); fn main() { } //~ E0277
//# s80_closure_const
static F: fn(u8) -> u8 = |x| x + 1; static G: &(dyn Fn(u8) -> u8 + Sync) = &|x| x + 1; fn main() { }
//# s81_thread_local_attr
#![feature(thread_local)]
use std::cell::Cell; #[thread_local] static S: Cell<u8> = Cell::new(1); fn main() { }
//# s82_in_const_block
use std::cell::Cell; struct A; impl A { fn f(&self) { static C: Cell<u8> = Cell::new(1); } } const _: () = { static D: *const u8 = core::ptr::null(); }; fn main() { } //~ E0277 E0277
//# s83_supertrait_generic
trait U<T> {} trait T: U<*const u8> + Sync {} static S: Option<&dyn T> = None; fn main() { }
//# s84_dyn_any
use std::any::Any; static S: Option<&(dyn Any + Send + Sync)> = None; static T: Option<Box<dyn Any + Send>> = None; fn main() { } //~ E0277
//# s85_dyn_debug_super
trait T: std::fmt::Debug + Send {} static S: Option<&dyn T> = None; fn main() { } //~ E0277

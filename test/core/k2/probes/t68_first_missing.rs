#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t68 (small-c-1230): t69's shape with a fault planted (RF_FAULTS, rf-first-missing: the first missing field alone).
// expect: refused E0063: missing field `ebb` in initializer of `Tide`
enum Tide { Slack, Run { ebb: i32, flood: i32, springs: bool } }
fn at_noon(knots: i32) -> Tide { if knots == 0 { Tide::Slack } else { Tide::Run { springs: knots > 3 } } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { match at_noon(argc) { Tide::Slack => 0, Tide::Run { ebb, .. } => ebb } }

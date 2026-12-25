//# regions-refused-10
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: what a `let`'s type says where its pattern is an enum's, a struct's, a reference or `_`
struct P<'s>(&'s str, u8); struct Q<'s, T> { a: &'s T, b: Option<(&'s T, u8)> } enum E<'s> { A(&'s str), B { x: &'s u8 } }
fn w1<'a>(x: &'a str) { let l = String::new(); let Some(o): Option<&'a str> = Some(&l) else { return }; }  //~ E0597
fn w2() { let l = String::new(); let P(x, _): P<'static> = P(&l, 1); } //~ E0597
fn w3(x: &u8) { let Q { a, .. }: Q<'static, u8> = Q { a: x, b: None }; } //~ codeless
fn w4() { let l = 1; let _: &'static u8 = &l; } //~ E0597
fn w5<'a, 'b>(x: &'a u8, y: &'b u8) { let _: (&'a u8, u8) = (y, 1); } //~ codeless
fn w6(x: &str) { let E::A(y): E<'static> = E::A(x) else { return }; } //~ codeless
fn w7(x: &str) { let Some(ref y): Option<&'static str> = Some(x) else { return }; } //~ codeless
fn w8(x: Option<&u8>) { let Some(y): &Option<&'static u8> = &x else { return }; } //~ codeless
fn main() {}

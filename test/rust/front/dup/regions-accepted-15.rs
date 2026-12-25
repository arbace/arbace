//# regions-accepted-15
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: regions-refused-10's neighbours that hold
struct P<'s>(&'s str, u8); struct Q<'s, T> { a: &'s T, b: Option<(&'s T, u8)> } enum E<'s> { A(&'s str), B { x: &'s u8 } }
fn a1<'a>(x: &'a str, q: Q<'a, u8>) -> &'a str { let l = String::new(); let Some(o): Option<&'a str> = Some(x) else { return x }; let P(p, _): P<'_> = P(&l, 1); let P(r, _): P<'a> = P(o, 1); let Some(s): Option<&str> = Some(&l) else { return r };
  let Q { a, b: Some((c, _)) }: Q<'a, u8> = q else { return x }; let _: &'a u8 = a; let _: &'static str = "a"; let _: &str = &l; let E::A(y): E<'a> = E::A(x) else { return x }; let sy = Some(y); let Some(z): &Option<&'a str> = &sy else { return x };
  let (_, _): (&'a str, &'static u8) = (x, &1); let mut u: Vec<&u8> = vec![]; let v = &mut u; let (Some(k), m): (Option<&'a str>, &mut Vec<&'a u8>) = (Some(z), v) else { return x }; m.push(c); k }
fn a2<'a>(v: &'a [Option<&'a str>]) -> usize { let mut n = 0; for i in 0..v.len() { let Some(x): Option<&'a str> = v[i] else { continue }; let [a, ..]: &'a [u8] = x.as_bytes() else { break }; let &[ref b, ..]: &'a [Option<&'a str>] = v else { break }; n += *a as usize; } n }
fn main() {}

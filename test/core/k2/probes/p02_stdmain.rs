// p02: a plain fn main with std, the status by std::process::exit
fn main() {
    let x: i32 = 40;
    std::process::exit(if x + 2 == 42 { 0 } else { 1 });
}

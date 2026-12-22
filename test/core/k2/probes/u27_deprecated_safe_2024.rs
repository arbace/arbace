// u27 (queue 827's fix round, L3): the same call in edition 2024 (the front's default): E0133; twin u26.
// expect: refused E0133: call to unsafe function `std::env::set_var` is unsafe and requires unsafe block
fn main() {
    std::env::set_var("ARBACE_U27", "1");
}

// Arbace's own WGSL (doc/js/SPEC.md §16, JS7.6): one module that reaches every rule of the grammar the crop's shaders and the
// fetched samples leave out. It is read and printed, never compiled: its names need not resolve. /* nested /* block */ ok */
enable f16, clip_distances,;
requires readonly_and_readwrite_storage_textures;
diagnostic(off, derivative_uniformity);
diagnostic(warning, chromium.unreachable_code,);

alias Vec = vec4<f32>;
const_assert 2 > 1;
;
override width: u32 = 64u;
@id(7) override height = 2.5e-1f;
const hex = 0x1Fu + 0X2a;
const hexf = 0x1.8p+3f + 0X.4p-1 + 0xa.fp2h;
const dec = .5 + 1. + 01.25 + 3e2 + 7h + 0f;
var<workgroup> tile: array<array<f32, 16>, 16>;
@group(1) @binding(2,) var tex: texture_storage_2d<rgba8unorm, write>;
struct S {
  @align(16) @size(32) a: vec3<f32>,
  @location(1) @interpolate(flat, either) b: u32,
  c: atomic<u32>
}

@must_use
fn helper(p: ptr<function, i32>, @builtin(sample_index) s: u32,) -> i32 {
  let t = array<i32, select(2, 3, 1 > 0)>(1, 2, 3);
  let u = (1 < 2) == (3 >= 2);
  let v = (1 << 2u) >> 1u;
  let w = t[0] - -t[1] - - - 1;
  let x = !true != false;
  let y = ~1 ^ 2 ^ 3;
  let z = 4 & 5 & 6;
  let q = 7 | 8;
  let r = *p % 2 / 1 * 3;
  let s2 = ((1 < 2) || (2 < 1)) || false;
  let s3 = true && false && true;
  let m = mat2x2(1, 2, 3, 4)[1].yx;
  return w + i32(s);
}

@compute @workgroup_size(8, 8, 1) @diagnostic(off, derivative_uniformity)
fn main(@builtin(local_invocation_id) id: vec3<u32>) {
  var a: i32 = 1;
  var b = 2;
  _ = a;
  a += 1; a -= 1; a *= 2; a /= 2; a %= 3; a &= 7; a |= 1; a ^= 2; a >>= 1u; a <<= 1u;
  a++;
  b--;
  (*&a) = helper(&a, 0u);
  tile[id.x][id.y] = 0.0;
  if a > b { a = b; } else if a < b { b = a; } else { discard; }
  @diagnostic(off, derivative_uniformity) if (a == b) {}
  switch a {
    case 1, 2,: { break; }
    case 3 { }
    case default, 4: {}
  }
  switch (b) @attr { default { } }
  loop {
    if a > 10 { break; }
    continuing {
      a++;
      break if a >= 20;
    }
  }
  loop { break; }
  for (var i = 0; i < 4; i++) { continue; }
  for (;;) { break; }
  for (helper(&a, 1u); ; a = a + 1) { break; }
  while a < 100 { a = a * 2; }
  { let shadow = 1; }
  helper(&a, 2u);
  const_assert true;
  return;
}

struct P { pos: vec2<f32>, vel: vec2<f32> };
@group(0) @binding(0) var<storage, read_write> ps: array<P>;
@compute @workgroup_size(64) fn step(@builtin(global_invocation_id) id: vec3<u32>) {
  let i = id.x;
  if (i >= arrayLength(&ps)) { return; }
  var p = ps[i];
  p.pos = fract(p.pos + p.vel * (1.0 / 60.0) + 1.0);
  ps[i] = p;
}

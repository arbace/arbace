struct U { proj: mat4x4<f32>, model: mat4x4<f32> };
@group(0) @binding(0) var<uniform> u: U;
struct Out { @builtin(position) pos: vec4<f32>, @location(0) color: vec3<f32> };
@vertex fn vs(@location(0) p: vec3<f32>, @location(1) c: vec3<f32>) -> Out {
  var o: Out;
  let w = u.model * vec4<f32>(p, 1.0);
  o.pos = u.proj * (w + vec4<f32>(0.0, 0.0, -4.0, 0.0));
  let light = 0.4 + 0.6 * max(dot(normalize(w.xyz), normalize(vec3<f32>(0.5, 0.8, 1.0))), 0.0);
  o.color = c * light;
  return o;
}
@fragment fn fs(i: Out) -> @location(0) vec4<f32> { return vec4<f32>(i.color, 1.0); }

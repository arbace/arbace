struct U { zoom: f32, x: f32, y: f32, aspect: f32 };
@group(0) @binding(0) var<uniform> u: U;
@group(0) @binding(1) var s: sampler;
@group(0) @binding(2) var t: texture_2d<f32>;
struct Out { @builtin(position) pos: vec4<f32>, @location(0) uv: vec2<f32> };
@vertex fn vs(@builtin(vertex_index) i: u32) -> Out {
  var c = array<vec2<f32>, 6>(vec2<f32>(-1.0, -1.0), vec2<f32>(1.0, -1.0), vec2<f32>(-1.0, 1.0),
                              vec2<f32>(-1.0, 1.0), vec2<f32>(1.0, -1.0), vec2<f32>(1.0, 1.0));
  var o: Out;
  let p = c[i] * 0.5 * u.zoom;
  o.pos = vec4<f32>(p.x / u.aspect + u.x, p.y + u.y, 0.0, 1.0);
  o.uv = vec2<f32>(c[i].x * 0.5 + 0.5, 0.5 - c[i].y * 0.5);
  return o;
}
@fragment fn fs(i: Out) -> @location(0) vec4<f32> { return textureSample(t, s, i.uv); }

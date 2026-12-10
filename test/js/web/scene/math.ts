// The scene's arithmetic, WA12's (wasm/demo/scene/main.go): WebGPU's perspective, the rotation about y, the cube and the
// particle field, as float32 the way the GPU reads them (a Float32Array rounds each value as Go's float32 conversion does).

/** a 4 by 4 matrix, column-major, as WGSL's mat4x4<f32> reads it */
export type Mat4 = Float32Array;

type Vec3 = readonly [number, number, number];

/** WebGPU's perspective projection (depth 0 to 1) */
export function perspective(fovy: number, aspect: number, near: number, far: number): Mat4 {
  const f = 1 / Math.tan(fovy / 2);
  return new Float32Array([
    f / aspect, 0, 0, 0,
    0, f, 0, 0,
    0, 0, far / (near - far), -1,
    0, 0, near * far / (near - far), 0,
  ]);
}

/** m set to the rotation by a about the y axis */
export function rotY(m: Mat4, a: number): void {
  const c = Math.cos(a), s = Math.sin(a);
  m.set([c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1]);
}

const FACES: readonly (readonly Vec3[])[] = [
  [[-1, -1, 1], [1, -1, 1], [1, 1, 1], [-1, 1, 1]],
  [[1, -1, -1], [-1, -1, -1], [-1, 1, -1], [1, 1, -1]],
  [[1, -1, 1], [1, -1, -1], [1, 1, -1], [1, 1, 1]],
  [[-1, -1, -1], [-1, -1, 1], [-1, 1, 1], [-1, 1, -1]],
  [[-1, 1, 1], [1, 1, 1], [1, 1, -1], [-1, 1, -1]],
  [[-1, -1, -1], [1, -1, -1], [1, -1, 1], [-1, -1, 1]],
];

const COLORS: readonly Vec3[] = [[1, 0.3, 0.3], [0.3, 1, 0.3], [0.3, 0.3, 1], [1, 1, 0.3], [0.3, 1, 1], [1, 0.3, 1]];

/** the cube: 36 vertices, each a position and a colour (a colour a face) */
export function cube(): Float32Array {
  const v: number[] = [];
  FACES.forEach((face, i) => {
    for (const k of [0, 1, 2, 0, 2, 3]) {
      v.push(...face[k], ...COLORS[i]);
    }
  });
  return new Float32Array(v);
}

/** the particle field: n particles on a 16 by 16 grid, their velocities by index (Go's float32 0.05 times an integer) */
export function particles(n: number): Float32Array {
  const p = new Float32Array(4 * n);
  const k = Math.fround(0.05);
  for (let i = 0; i < n; i++) {
    p[4 * i] = (i % 16) / 16;
    p[4 * i + 1] = Math.floor(i / 16) / 16;
    p[4 * i + 2] = k * ((i % 7) - 3);
    p[4 * i + 3] = k * ((i % 5) - 2);
  }
  return p;
}

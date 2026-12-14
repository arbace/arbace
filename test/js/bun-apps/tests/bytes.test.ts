// JS11.4 STALL (js/bun/http/bun-serve-static-stress-*.test.ts): toEqual and toStrictEqual compare ArrayBuffers, DataViews and typed
// arrays by their bytes at once (the host's bytesEqual), as Bun compares their raw bytes: toStrictEqual for every type (+0 and -0,
// two NaN payloads apart), toEqual too but for the float arrays (element by element by ==: +0 equals -0, a NaN equals none but in
// the same memory; Bun's src/jsc/bindings/bindings.cpp, looseFloatContentsEqual at line 713, used at 1736-1749, the memory itself at
// 1727). A 4 MiB comparison took 6 to 9 s element by element.
import { describe, expect, test } from "bun:test";

const MiB4 = 4 * 1024 * 1024;

describe("bytes", () => {
  test("4 MiB buffers and arrays, at once", () => {
    const a = new Uint8Array(MiB4).fill(7), b = new Uint8Array(MiB4).fill(7);
    const t = performance.now();
    expect(a.buffer).toStrictEqual(b.buffer);
    expect(a).toStrictEqual(b);
    expect(new Float64Array(a.buffer)).toEqual(new Float64Array(b.buffer));
    expect(performance.now() - t).toBeLessThan(1000);
  });
  test("one byte apart, the last", () => {
    const a = new Uint8Array(MiB4).fill(7), b = new Uint8Array(MiB4).fill(7);
    b[MiB4 - 1] = 8;
    expect(a).not.toStrictEqual(b);
    expect(a).not.toEqual(b);
    expect(a.buffer).not.toEqual(b.buffer);
    expect(new DataView(a.buffer)).not.toEqual(new DataView(b.buffer));
  });
  test("views of other offsets, the same bytes", () => {
    const a = new Uint8Array([0, 1, 2, 3, 4, 5]), b = new Uint8Array([9, 9, 1, 2, 3, 4]);
    expect(new Uint8Array(a.buffer, 1, 4)).toStrictEqual(new Uint8Array(b.buffer, 2, 4));
    expect(new DataView(a.buffer, 1, 4)).toStrictEqual(new DataView(b.buffer, 2, 4));
    expect(new DataView(a.buffer, 1, 4)).not.toEqual(new DataView(b.buffer, 2, 3));
    expect(new Uint16Array([1, 2])).not.toEqual(new Uint16Array([1, 2, 3]));
  });
  test("+0 and -0", () => {
    expect(new Float64Array([0])).not.toStrictEqual(new Float64Array([-0]));
    expect(new Float32Array([0])).not.toStrictEqual(new Float32Array([-0]));
    expect(new Float64Array([0])).toEqual(new Float64Array([-0]));
  });
  test("NaN payloads", () => {
    const x = new Float64Array([NaN]), y = new Float64Array(1);
    const v = new DataView(y.buffer);
    v.setUint32(0, 1, true);
    v.setUint32(4, 0x7ff80000, true);
    expect(Number.isNaN(y[0])).toBe(true);
    expect(x).toStrictEqual(new Float64Array([NaN]));
    expect(x).not.toStrictEqual(y);
    expect(x).not.toEqual(y);
    expect(x).not.toEqual(new Float64Array([NaN]));
    expect(x).toEqual(new Float64Array(x.buffer));
  });
});

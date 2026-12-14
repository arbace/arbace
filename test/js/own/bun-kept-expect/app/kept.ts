import { expect } from "bun:test";

let kept: any;
export const keep = () => (kept ??= expect(25));

import { expect } from "bun:test";
expect.extend({ toBeEven(x: number) { return { pass: x % 2 === 0, message: () => x + " is odd" }; } });

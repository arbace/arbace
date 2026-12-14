// A preload as Bun's repository's test/preload.ts is: a matcher of its own and the environment, set before each test file.
import { expect } from "bun:test";
expect.extend({
  toBeSeven(x: unknown) {
    return { pass: x === 7, message: () => "expected " + String(x) + " to be seven" };
  },
});
process.env.FROM_PRELOAD = "set by the preload";
console.log("preload: ran");

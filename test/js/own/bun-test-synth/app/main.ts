// JS11.4 last-T round 2: an expect() failure whose message cannot be allocated under the synthetic allocation limit
// (bun:internal-for-testing's setSyntheticAllocationLimitForTesting) is thrown as Bun throws it, an Error with the fallback
// message "The error message exceeds the maximum string length" (error-message-string-length-limit.test.ts); a message under the
// limit, an AssertionError with its own text: the label in the signature's place, Expected and Received after it (Bun at
// a7733435cf40: src/runtime/test_runner/expect.rs:752-756; its test expect-label.test.ts:14).
import { setSyntheticAllocationLimitForTesting } from "bun:internal-for-testing";
import { expect } from "bun:test";
const show = (label: string, f: () => void) => {
  try {
    f();
    console.log(label + ": did not throw");
  } catch (e: any) {
    console.log(label + ": " + e.name + ": " + e.message.slice(0, 60) + (e.message.length > 60 ? " (" + e.message.length + " characters)" : ""));
  }
};
setSyntheticAllocationLimitForTesting(1024 * 1024);
const long = Buffer.alloc(1024 * 1024 - 16, "a").toString();
show("long custom message", () => expect(1, long).toBe(2));
show("short custom message", () => expect(1, "short").toBe(2));
show("long message under a larger limit", () => {
  setSyntheticAllocationLimitForTesting(4 * 1024 * 1024);
  expect(1, long).toBe(2);
});

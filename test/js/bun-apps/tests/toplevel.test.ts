// Arbace's own bun:test suite (JS10.2): an error thrown at a file's top level after its tests are declared.
import { test, expect } from "bun:test";

test("declared before the throw", () => { expect(1).toBe(1); });
throw new Error("top level broke");

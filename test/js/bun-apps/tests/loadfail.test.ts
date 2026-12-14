// Arbace's own bun:test suite (JS10.2): a file whose import fails: its load fails, and so does each test it declared before.
import { test } from "bun:test";
import "./lib/missing.ts";

test("never collected", () => {});

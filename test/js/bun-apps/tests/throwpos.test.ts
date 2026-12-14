import { expect, test } from "bun:test";

// The place of a throw statement's new expression in a TypeScript file: under bun test its closing parenthesis (bun run puts it at
// the constructor's name: own/bun-stackpos), JS11.4 QB2.
function thrown(): Error { try { throw new Error("here"); } catch (e) { return e as Error; } }

test("a throw in a TypeScript test file is placed at its closing parenthesis", () => {
  expect(/throwpos\.test\.ts:(\d+:\d+)/.exec(thrown().stack!)![1]).toBe("5:56");
});

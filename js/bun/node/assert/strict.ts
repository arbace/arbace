// node:assert/strict: node:assert's strict mode.
import assert from "node:assert";
const s = assert.strict;
export default s;
export const {
  ok, fail, equal, notEqual, strictEqual, notStrictEqual, deepEqual, notDeepEqual, deepStrictEqual, notDeepStrictEqual,
  partialDeepStrictEqual, throws, doesNotThrow, rejects, doesNotReject, match, doesNotMatch, ifError, AssertionError,
  CallTracker, strict,
} = s;

// bun:internal-for-testing's exposedInternals (JS11.4): Bun's `exposedInternals[id]`, the internal modules of its runtime that
// its tests reach by name ("internal/validators", "internal/fixed_queue", ...). One entry per internal module, each in a block
// of its own below so a slice that provides another adds its block and its line in `exposedInternals` without touching these.
// Arbace's own, from the statements of the tests that read them (Node's lib/internal/validators.js's documented behaviour).
import { FixedQueue } from "arbace:layer/internal/fixed_queue";
import {
  validateObject, kValidateObjectNone, kValidateObjectAllowNullable, kValidateObjectAllowArray, kValidateObjectAllowFunction,
  kValidateObjectAllowObjects, kValidateObjectAllowObjectsAndNull,
} from "arbace:layer/internal/validators";

// ---- internal/validators ----
const validators = {
  validateObject,
  kValidateObjectNone,
  kValidateObjectAllowNullable,
  kValidateObjectAllowArray,
  kValidateObjectAllowFunction,
  kValidateObjectAllowObjects,
  kValidateObjectAllowObjectsAndNull,
};

// ---- the table ----
export const exposedInternals: any = {
  "internal/validators": validators,
  "internal/fixed_queue": FixedQueue,
};

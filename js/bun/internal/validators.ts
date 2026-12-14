// The layer's validators that take flags (Node's lib/internal/validators.js's documented behaviour, as its tests state it):
// validateObject with kValidateObject*, shared by node:util and bun:internal-for-testing's exposedInternals["internal/validators"].
// It follows that file's validateObject (Copyright Joyent, Inc. and other Node
// contributors, MIT: LICENSE.md, "Node.js").
import { argType } from "arbace:layer/internal/errors";

export const kValidateObjectNone = 0;
export const kValidateObjectAllowNullable = 1 << 0;
export const kValidateObjectAllowArray = 1 << 1;
export const kValidateObjectAllowFunction = 1 << 2;
export const kValidateObjectAllowObjects = kValidateObjectAllowArray | kValidateObjectAllowFunction;
export const kValidateObjectAllowObjectsAndNull = kValidateObjectAllowNullable | kValidateObjectAllowArray | kValidateObjectAllowFunction;

export function validateObject(value: any, name: string, options: number = kValidateObjectNone): void {
  if (options === kValidateObjectNone) {
    if (value === null || Array.isArray(value) || typeof value !== "object") throw argType(name, "of type object", value);
    return;
  }
  if (!(options & kValidateObjectAllowNullable) && value === null) throw argType(name, "of type object", value);
  if (!(options & kValidateObjectAllowArray) && Array.isArray(value)) throw argType(name, "of type object", value);
  if (typeof value !== "object" && (!(options & kValidateObjectAllowFunction) || typeof value !== "function")) {
    throw argType(name, "of type object", value);
  }
}

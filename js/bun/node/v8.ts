// node:v8 (JS11.4): isStringOneByteRepresentation, whether a string is held in one byte a code unit (jsi's strings are held
// in one byte while every code unit is below 0x100 and they were made so, as V8's and JavaScriptCore's are: node_util.go's
// isOneByte). The heap's statistics, snapshots, serialization and the flags are not provided yet.
import un from "arbace:native/util";
import { argType } from "arbace:layer/internal/errors";

export function isStringOneByteRepresentation(content: any): boolean {
  if (typeof content !== "string") throw argType("content", "of type string", content);
  return un.isOneByte(content);
}

export default { isStringOneByteRepresentation };

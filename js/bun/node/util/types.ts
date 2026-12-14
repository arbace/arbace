// node:util/types: node:util's types.
import { types } from "node:util";
export default types;
export const {
  isAnyArrayBuffer, isArrayBuffer, isSharedArrayBuffer, isArrayBufferView, isTypedArray, isUint8Array, isUint8ClampedArray,
  isUint16Array, isUint32Array, isInt8Array, isInt16Array, isInt32Array, isFloat16Array, isFloat32Array, isFloat64Array,
  isBigInt64Array, isBigUint64Array, isDataView, isDate, isRegExp, isMap, isSet, isWeakMap, isWeakSet, isMapIterator,
  isSetIterator, isPromise, isProxy, isNativeError, isAsyncFunction, isGeneratorFunction, isGeneratorObject,
  isArgumentsObject, isModuleNamespaceObject, isBoxedPrimitive, isNumberObject, isStringObject, isBooleanObject,
  isBigIntObject, isSymbolObject, isWeakRef, isExternal, isEventTarget, isKeyObject, isCryptoKey,
} = types;

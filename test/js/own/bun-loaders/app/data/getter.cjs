globalThis.getterCalls = 0;
Object.defineProperty(exports, "__esModule", { get() { globalThis.getterCalls++; return true; } });
exports.default = "default";
exports.named = "named";

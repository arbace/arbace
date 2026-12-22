// CR11's JavaScript sample, a module (doc/core/SPEC.md §29.4; queue 782): module-body, import.meta, a dynamic import and a
// top-level await, lowered with jsi lower --module.
export const answer = 42;
export function twice(x) { return x * 2; }
const meta = typeof import.meta;
const missing = await import('./js_sample_missing.js').catch(() => null);
print(meta + ' ' + twice(answer) + ' ' + (missing === null));

export function f() {}
const g = globalThis;
g.metas.push(new WeakRef(import.meta));
g.functions.push(new WeakRef(f));

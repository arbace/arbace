// math: evaluated once however many modules import it.
let evaluations = 0;
evaluations++;
export let calls = 0;
export function square(x) { calls++; return x * x; }
export const PI = 3.14159;
export function count() { return evaluations; }

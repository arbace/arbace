export const x = 42;
const chunk = await import("./chunk.mjs");
export const result = chunk.handler();

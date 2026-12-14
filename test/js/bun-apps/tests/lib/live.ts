// A module whose bindings modmock.test.ts patches (mock.module of a module already imported).
export let value = 1;
export function twice(): number {
  return value * 2;
}

// A module modmock.test.ts spies on through its namespace.
export function greet(name: string): string {
  return "hello " + name;
}
export function greetAll(names: string[]): string[] {
  return names.map(n => greet(n));
}

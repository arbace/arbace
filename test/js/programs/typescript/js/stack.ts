// A generic stack with an interface and a type alias: types erased by the strip.
export interface Sized { readonly size: number; }
export type Pair<A, B> = [A, B];

export class Stack<T> implements Sized {
  private items: T[] = [];
  push(...xs: T[]): this { this.items.push(...xs); return this; }
  pop(): T | undefined { return this.items.pop(); }
  get size(): number { return this.items.length; }
  peekPair(): Pair<T | undefined, number> { return [this.items[this.items.length - 1], this.size]; }
}

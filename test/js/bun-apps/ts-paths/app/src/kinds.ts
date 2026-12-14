export enum Color { Red, Green = 5, Blue }
export namespace Geometry {
  export const PI = 3.14159;
  export function circle(r: number): number {
    return PI * r * r;
  }
}

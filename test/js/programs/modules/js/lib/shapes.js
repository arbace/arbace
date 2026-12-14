import { PI, square } from "./math.js";
export class Circle {
  constructor(r) { this.r = r; this.name = "circle"; }
  area() { return PI * square(this.r); }
}
export class Square {
  constructor(s) { this.s = s; this.name = "square"; }
  area() { return square(this.s); }
}
export const total = (list) => list.reduce((t, s) => t + s.area(), 0);

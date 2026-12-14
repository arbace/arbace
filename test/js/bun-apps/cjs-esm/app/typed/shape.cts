interface Shape { area(r: number): number }
const shape: Shape = { area: (r: number): number => r * r * 3 };
export = shape;

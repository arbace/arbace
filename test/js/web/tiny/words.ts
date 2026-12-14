export type Line = string;

export const TIMES: number = 2;

export function shout(s: string): Line {
  return s.toUpperCase() + "!".repeat(TIMES);
}

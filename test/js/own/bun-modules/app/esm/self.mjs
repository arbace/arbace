import * as Self from "./self.mjs";
export function check() {
  const out = [Self.__esModule];
  Self.__esModule = true;
  out.push(Self.__esModule);
  Self.__esModule = false;
  out.push(Self.__esModule === undefined);
  out.push(require("./self.mjs").__esModule, Self.__esModule, Object.getOwnPropertyNames(Self).length, "__esModule" in Self);
  return out;
}

import path = require("node:module");
function describe(): string {
  return "legacy.cts (CommonJS), node:module has createRequire: " + (typeof path.createRequire);
}
export = { describe };

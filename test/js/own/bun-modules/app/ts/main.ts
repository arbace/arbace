const viaImport = (await import("./mixed.ts")).default;
const viaRequire = require("./mixed.ts");
export default { import: viaImport, require: viaRequire, same: viaImport === viaRequire };

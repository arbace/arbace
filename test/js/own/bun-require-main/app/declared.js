import { sep } from "path";
const module = require.main;
globalThis.said = ["its own module", require.main === module, require.main !== module, sep];

import { sep } from "path";
const inner = (module, require) => [require.main === module, require.main !== module];
const half = module => require.main === module;
globalThis.said = ["parameters", inner(1, { main: 1 }), inner(1, { main: 2 }), half(require.main), "the file's", require.main === module, sep];

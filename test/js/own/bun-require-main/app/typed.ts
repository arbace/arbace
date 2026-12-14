import { sep } from "path";
const main: boolean = require.main === module;
(globalThis as any).said = ["TypeScript", main, (require.main as any) === module, sep];

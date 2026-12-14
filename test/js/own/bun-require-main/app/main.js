import "fs"; console.log(JSON.stringify([typeof require, import.meta.main, !import.meta.main, require.main === module, require.main !== module]));
// `require.main === module` in an ES module is import.meta.main to Bun's parser (==, != and !== too, either side first), and the call
// module.require(x) is require(x): module is then not used, and the file stays a module. Its two programs of this are the line above
// and own/bun-require-main-cjs. Where the file declares require or module, the names are its own; beside another use of module the
// file is refused as before, its notes counting that use.
import { forms } from "./imported.js";
import { called } from "./called.js";
console.log("the entry", JSON.stringify([require.main == module, module === require.main, require.main != module, module !== require["main"]]), (() => (require.main) === (module))());
console.log("an imported module", JSON.stringify(forms()));
console.log("module.require", called());
for (const file of ["./declared.js", "./parameter.js", "./typed.ts", "./beside.js", "./chain.js", "./other-member.js"]) {
  const said = e => [e.name, e.message, ...(e.notes ?? []).map(n => n.text)].join(" | ");
  console.log(file, await import(file).then(m => JSON.stringify(m.default ?? globalThis.said), said));
  delete globalThis.said;
}
const main = Bun.main;
Bun.main = "/app/imported.js";
console.log("Bun.main another", require.main === module, JSON.stringify(forms()));
Bun.main = main;

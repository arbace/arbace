// A file that only imports and uses the free module or exports beside it is CommonJS to Bun's parser, where an import statement cannot
// stand: import() and require() of it fail with a BuildMessage that names the import and says what to write and which name it was
// (JS11.4; build-error.test.ts). Its neighbours load: a name the file declares, a property or a string of that name, an export or a
// top-level await beside it (an ES module, where module is undefined), a TypeScript import of types alone. An identifier whose
// escape gives a character that cannot stand there is named whole. And names declared twice are all reported, in an AggregateError of
// their BuildMessages (256 at most, as Bun's), one alone as itself. Queue 687 (JSS95): the parser goes on past what Bun's goes on past
// (a token, a semicolon or an identifier that is not there; a name declared twice), so one declared twice before another error of the
// text is reported with it, and a text with several syntax errors reports them all.
const said = (e: any) => [e.name, e.message.replaceAll(import.meta.dir, ""), ...(e.notes ?? []).map((n: any) => n.text)].join(" | ");

for (const file of ["./mixed.js", "./both.js", "./typeof.mjs", "./values.ts"]) {
  let byImport = "loaded", byRequire = "loaded";
  try { await import(file); } catch (e) { byImport = said(e); }
  try { require(file); } catch (e) { byRequire = said(e); }
  console.log(file, byImport, byImport === byRequire ? "(require the same)" : byRequire);
}
console.log(await import("./mixed.js").catch(e => Bun.inspect(e).replaceAll(import.meta.dir, "")));

for (const file of ["./declared.js", "./shadowed.js", "./exporting.js", "./awaiting.js", "./types.ts"])
  console.log(file, JSON.stringify((await import(file)).default ?? globalThis.heard));

for (const file of ["./first.js", "./pragma.js", "./inside.js"]) {
  let byImport = "loaded", byRequire = "loaded";
  try { await import(file); } catch (e) { byImport = said(e); }
  try { require(file); } catch (e) { byRequire = said(e); }
  console.log(file, byImport, byImport === byRequire ? "(require the same)" : byRequire);
}

for (const file of ["./twice.js", "./once.js", "./other.js", "./many.js", "./broken.ts"]) {
  const errors: any[] = [];
  await import(file).catch(e => errors.push(e));
  try { require(file); } catch (e) { errors.push(e); }
  const all = errors.map(e => [said(e), e instanceof AggregateError, ...(e.errors ?? []).slice(0, 3).map((x: any) => said(x) + " at " + x.position.line + ":" + x.position.column), e.errors?.length]);
  console.log(file, JSON.stringify(all[0]), JSON.stringify(all[0]) === JSON.stringify(all[1]) ? "(require the same)" : JSON.stringify(all[1]));
}
console.log(Bun.inspect(await import("./twice.js").catch(e => e)).replaceAll(import.meta.dir, ""));

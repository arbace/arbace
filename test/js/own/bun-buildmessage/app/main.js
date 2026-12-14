// A module that does not parse, loaded by running code (JS11.4 H round 2): import() and require() throw a BuildMessage in
// Bun's parser's words, its position and its note (where the name was declared first), printed as Bun's logger prints it.
try {
  await import("./bad.js");
} catch (e) {
  console.log(e.name, e.constructor.name, e instanceof Error, JSON.stringify(e.message));
  console.log(e.position.line, e.position.column, JSON.stringify(e.position.lineText), e.notes.length, JSON.stringify(e.notes[0].text));
  console.log(Bun.inspect(e));
}
try {
  require("./bad.js");
} catch (e) {
  console.log("require:", e.name, JSON.stringify(e.message));
}
await import("./bad.js");

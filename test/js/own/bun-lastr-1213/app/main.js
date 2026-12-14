// JS11.4 last-R: the resolver's notes printed with a failed resolution, and require() of a blob: URL's module.
const bun = process.execPath;

// 1. a package.json that does not parse is a note of the resolution that fails (the line, a caret, the note, its place)
const child = Bun.spawnSync({ cmd: [bun, "/app/entry.js"], cwd: "/app", stdout: "pipe", stderr: "pipe" });
console.log("child status", child.exitCode);
// the version note names the platform's own architecture (process.arch): stated as ARCH, so the statement holds on amd64 and arm64
console.log(child.stderr.toString().replace(` (Linux ${process.arch})`, " (Linux ARCH)"));

// 2. the same failure caught: a ResolveMessage whose message is Node's text, with the notes only in the report
try {
  require("badjson");
} catch (e) {
  console.log(e.constructor.name, e.code, e.message.split("\n")[0]);
}

// 3. require() of a blob: URL's module is its ES module; one that does not parse is a BuildMessage
const blobURL = code => URL.createObjectURL(new Blob([code], { type: "application/javascript" }));
console.log("good", require(blobURL("export default 41 + 1;\n")).default);
let bad;
try {
  require(blobURL("export default /BADD~!!!!;\n"));
} catch (e) {
  bad = e;
}
console.log(bad.constructor.name, bad.name, bad instanceof Error, typeof BuildMessage, bad.level, bad.position.line, bad.position.lineText);
console.log(String(bad.message).length > 0, bad.notes.length);
try {
  await import(blobURL("export default /BADD~!!!!;\n"));
} catch (e) {
  console.log("import()", e.constructor.name);
}
// a revoked URL is no module
const url = blobURL("export default 1;\n");
URL.revokeObjectURL(url);
try {
  require(url);
} catch (e) {
  console.log("revoked", e.constructor.name, e.code);
}

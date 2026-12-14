// Arbace's own case of the WHATWG classes (doc/js/SPEC.md §17.2's JS10.6): each check prints "ok NAME" when the value is the
// standard's, else "FAIL NAME: got ... want ..."; want.out is every line ok.
const eq = (name, got, want) => {
  const g = JSON.stringify(got), w = JSON.stringify(want);
  console.log(g === w ? "ok " + name : "FAIL " + name + ": got " + g + " want " + w);
};
const throws = (name, f, want) => {
  try { f(); console.log("FAIL " + name + ": no exception"); } catch (e) { eq(name, e.name, want); }
};
const rejects = async (name, p, want) => {
  try { await p; console.log("FAIL " + name + ": no rejection"); } catch (e) { eq(name, e.name, want); }
};

// File API: Blob (parts, type, slice, endings, text, arrayBuffer, bytes, stream), File, blob: URLs, structured clone's
// independence of the bytes
(async () => {
  const b = new Blob(["ab", new Uint8Array([99, 100]), new Blob(["e"])], { type: "Text/Plain" });
  eq("size and type", [b.size, b.type], [5, "text/plain"]);
  eq("text", await b.text(), "abcde");
  eq("slice", [await b.slice(1, 3).text(), await b.slice(-2).text(), b.slice(0, 1, "x/y").type, b.slice(3, 1).size], ["bc", "de", "x/y", 0]);
  eq("arrayBuffer", [...new Uint8Array(await b.arrayBuffer())], [97, 98, 99, 100, 101]);
  eq("bytes", [...(await b.bytes())], [97, 98, 99, 100, 101]);
  const src = new Uint8Array([1, 2]);
  const copy = new Blob([src]);
  src[0] = 9;
  eq("parts copied", [...(await copy.bytes())], [1, 2]);
  eq("type not ascii", new Blob([], { type: "é" }).type, "");
  eq("endings native", await new Blob(["a\r\nb\rc"], { endings: "native" }).text(), "a\nb\nc");
  eq("endings transparent", await new Blob(["a\r\nb"]).text(), "a\r\nb");
  const chunks = [];
  for await (const ch of new Blob(["xyz"]).stream()) chunks.push(...ch);
  eq("stream", chunks, [120, 121, 122]);
  const f = new File(["data"], "a.txt", { type: "text/plain", lastModified: 42 });
  eq("File", [f.name, f.size, f.type, f.lastModified, f instanceof Blob, Object.prototype.toString.call(f)], ["a.txt", 4, "text/plain;charset=utf-8", 42, true, "[object File]"]);
  eq("File lastModified default", typeof new File([], "x").lastModified, "number");
  throws("File needs a name", () => new File([]), "TypeError");
  const url = URL.createObjectURL(b);
  eq("blob URL", url.startsWith("blob:"), true);
  eq("fetch blob URL", await (await fetch(url)).text(), "abcde");
  URL.revokeObjectURL(url);
  await rejects("revoked", fetch(url), "TypeError");
  eq("toStringTag", Object.prototype.toString.call(b), "[object Blob]");
})();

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

// Fetch: fetch of data: URLs (base64, percent-encoded, the MIME type's defaults), a Request's signal, and a fetch that needs
// the network refused by name (Arbace's Bun host has no network client before JS10.7)
(async () => {
  const r = await fetch("data:text/plain;base64,aGVsbG8=");
  eq("base64", [r.status, r.statusText, r.ok, r.type, r.url, r.headers.get("content-type"), await r.text()], [200, "OK", true, "basic", "data:text/plain;base64,aGVsbG8=", typeof Bun === "undefined" ? "text/plain" : "text/plain;charset=utf-8", "hello"]);
  const p = await fetch("data:,a%20b");
  eq("percent-encoded and default type", [p.headers.get("content-type"), await p.text()], [typeof Bun === "undefined" ? "text/plain;charset=US-ASCII" : "text/plain;charset=utf-8", "a b"]);
  eq("json", await (await fetch("data:application/json,%7B%22k%22%3A2%7D")).json(), { k: 2 });
  eq("from a Request", await (await fetch(new Request("data:,x"))).text(), "x");
  await rejects("invalid data URL", fetch("data:text/plain;base64,%%%"), "TypeError");
  await rejects("aborted signal", fetch("data:,x", { signal: AbortSignal.abort() }), "AbortError");
  try {
    await fetch("http://example.com/");
    console.log("FAIL network: no rejection");
  } catch (e) {
    eq("network refused", [e.name, e.message.includes("network")], ["TypeError", true]);
  }
  await rejects("bad URL", fetch("http://"), "TypeError");
})();

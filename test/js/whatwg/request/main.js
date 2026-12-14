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

// Fetch: Request (method normalization, the URL, the init members and their enums, body rules, clone, from another
// Request, the signal); on the Bun host a string body's implied type is Bun's spelling,
// text/plain;charset=utf-8 (whatwg.Options.Bun; the standard's is text/plain;charset=UTF-8)
(async () => {
  const r = new Request("http://example.com/a/../b?q#f", { method: "post", body: "payload", headers: { "X-T": "1" } });
  eq("basics", [r.method, r.url, r.headers.get("x-t"), r.headers.get("content-type"), r.bodyUsed], ["POST", "http://example.com/b?q#f", "1", "text/plain;charset=utf-8", false]);
  eq("defaults", [r.mode, r.credentials, r.cache, r.redirect, r.referrer, r.referrerPolicy, r.integrity, r.keepalive, r.destination], ["cors", "same-origin", "default", "follow", "about:client", "", "", false, ""]);
  eq("custom method kept", new Request("http://h/", { method: "patch" }).method, "patch");
  eq("known methods upper-cased", new Request("http://h/", { method: "delete" }).method, "DELETE");
  throws("forbidden method", () => new Request("http://h/", { method: "CONNECT" }), "TypeError");
  throws("invalid method", () => new Request("http://h/", { method: "a b" }), "TypeError");
  throws("relative URL", () => new Request("/x"), "TypeError");
  // on the Bun host Bun's Request takes a URL with credentials, kept in its url (JS11.4 F2: its fetch sends them as Basic credentials,
  // never on the request line); the standard refuses it
  if (typeof Bun === "undefined") throws("credentials in URL", () => new Request("http://u:p@h/"), "TypeError");
  else eq("credentials in URL", new Request("http://u:p@h/").url, "http://u:p@h/");
  // on the Bun host Bun's Request takes a body on GET (JS11.4f: Bun's rule; its fetch refuses the request, the serve glue)
  eq("GET with body, Bun's rule", await new Request("http://h/", { body: "x" }).text(), "x");
  throws("bad enum", () => new Request("http://h/", { mode: "sideways" }), "TypeError");
  const c = r.clone();
  eq("clone", [await c.text(), r.bodyUsed, c.bodyUsed], ["payload", false, true]);
  eq("body after clone", await r.text(), "payload");
  await rejects("used twice", r.text(), "TypeError");
  throws("clone of used", () => r.clone(), "TypeError");
  const base = new Request("http://h/", { method: "PUT", body: "moved", redirect: "manual" });
  const next = new Request(base, { headers: { a: "b" } });
  // on the Bun host new Request(request) copies the input's body, the input left readable (JS11.4k: Bun's rule, its
  // test/js/web/request/request.test.ts; the standard's moves it, the input used)
  eq("from a Request", [next.method, next.redirect, next.headers.get("a"), await next.text(), base.bodyUsed], ["PUT", "manual", "b", "moved", false]);
  await base.text();
  throws("from a used Request", () => new Request(base), "TypeError");
  const ac = new AbortController();
  const withSignal = new Request("http://h/", { signal: ac.signal });
  ac.abort("bye");
  eq("signal follows", [withSignal.signal.aborted, withSignal.signal.reason], [true, "bye"]);
  eq("json and arrayBuffer", [await new Request("http://h/", { method: "POST", body: '{"a":[1]}' }).json(), new Uint8Array(await new Request("http://h/", { method: "POST", body: new Uint8Array([5, 6]) }).arrayBuffer()).length], [{ a: [1] }, 2]);
  eq("no body", [new Request("http://h/").body, await new Request("http://h/").text()], [null, ""]);
  eq("toStringTag", Object.prototype.toString.call(r), "[object Request]");
})();

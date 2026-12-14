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

// Fetch: Response (status, statusText, ok, headers, the body read once, clone by tee, a stream body, the statics
// error, redirect and json, the body kinds' Content-Type); on the Bun host Bun's spellings (whatwg.Options.Bun): the
// implied types text/plain;charset=utf-8 and application/json;charset=utf-8, a redirect's URL that is not absolute kept
(async () => {
  const r = new Response("hello", { status: 201, statusText: "Made", headers: { "X-Y": "z" } });
  eq("basics", [r.status, r.statusText, r.ok, r.type, r.url, r.redirected, r.headers.get("x-y"), r.headers.get("content-type")], [201, "Made", true, "default", "", false, "z", "text/plain;charset=utf-8"]);
  const c = r.clone();
  eq("clone and read both", [await r.text(), await c.text()], ["hello", "hello"]);
  eq("bodyUsed", [r.bodyUsed, c.bodyUsed], [true, true]);
  await rejects("body read once", r.text(), "TypeError");
  await rejects("body read once, another reader", r.arrayBuffer(), "TypeError");
  throws("clone after use", () => r.clone(), "TypeError");
  const sr = new Response(new ReadableStream({ start(ctl) { ctl.enqueue(new TextEncoder().encode("str")); ctl.enqueue(new TextEncoder().encode("eam")); ctl.close(); } }));
  const sc = sr.clone();
  eq("stream body and its clone", [await sr.text(), await sc.text()], ["stream", "stream"]);
  const rb = new Response("abc");
  const reader = rb.body.getReader();
  eq("body stream", [(await reader.read()).value.length, rb.bodyUsed], [3, true]);
  await rejects("locked body", rb.text(), "TypeError");
  eq("empty", [new Response().body, new Response().status, await new Response().text()], [null, 200, ""]);
  eq("null body status", new Response(null, { status: 204 }).status, 204);
  // the Bun host takes a body with a null body status, which its server never writes (JS11.4p; Bun's serve.test.ts, "does not
  // write body bytes for null body statuses"), where the standard refuses it
  eq("204 with body", new Response("x", { status: 204 }).status, 204);
  throws("status range", () => new Response("", { status: 99 }), "RangeError");
  const e = Response.error();
  eq("error", [e.type, e.status, e.ok, e.statusText], ["error", 0, false, ""]);
  const rd = Response.redirect("http://h/x", 307);
  eq("redirect", [rd.status, rd.headers.get("location"), rd.body], [307, "http://h/x", null]);
  throws("redirect status", () => Response.redirect("http://h/", 200), "RangeError");
  eq("redirect, a relative URL kept", Response.redirect("/login?next=1#a").headers.get("location"), "/login?next=1#a");
  throws("redirect, a relative URL beyond a header value's bytes", () => Response.redirect("/\u20ac"), "TypeError");
  const j = Response.json({ a: [1, 2] }, { status: 202, headers: { "x-j": "1" } });
  eq("json", [j.status, j.headers.get("content-type"), j.headers.get("x-j"), await j.json()], [202, "application/json;charset=utf-8", "1", { a: [1, 2] }]);
  throws("json of undefined", () => Response.json(undefined), "TypeError");
  eq("blob body type", [new Response(new Blob(["x"], { type: "a/b" })).headers.get("content-type"), new Response(new Uint8Array([1])).headers.get("content-type")], ["a/b", null]);
  const bl = await new Response("zz", { headers: { "content-type": "text/x" } }).blob();
  eq("blob()", [bl.size, bl.type], [2, "text/x"]);
  eq("bytes()", [...(await new Response("AB").bytes())], [65, 66]);
  await rejects("invalid json", new Response("{").json(), "SyntaxError");
  const src = new Blob(["hello"]);
  new Uint8Array(await new Response(src).arrayBuffer()).fill(120);
  (await new Request("http://h/", { method: "POST", body: src }).bytes()).fill(120);
  eq("a body's bytes not shared with its Blob", await src.text(), "hello");
  eq("toStringTag", Object.prototype.toString.call(j), "[object Response]");
})();

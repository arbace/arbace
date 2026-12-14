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

// XHR: FormData (append, set, get, getAll, has, delete, iteration, Blob entries as Files), and bodies of multipart/form-data
// and application/x-www-form-urlencoded both ways
(async () => {
  const fd = new FormData();
  fd.append("a", "1");
  fd.append("a", "2");
  fd.append("b", "x\ny");
  fd.append("f", new Blob(["content"], { type: "text/plain" }));
  fd.append("g", new Blob(["G"]), "g.bin");
  eq("get and getAll", [fd.get("a"), fd.getAll("a"), fd.has("b"), fd.get("none")], ["1", ["1", "2"], true, null]);
  eq("Blob becomes File", [fd.get("f") instanceof File, fd.get("f").name, fd.get("g").name, fd.get("f").type], [true, "blob", "g.bin", "text/plain;charset=utf-8"]);
  fd.set("a", "3");
  eq("set", fd.getAll("a"), ["3"]);
  eq("keys in order", [...fd.keys()], ["a", "b", "f", "g"]);
  fd.delete("g");
  eq("delete", fd.has("g"), false);
  throws("filename needs a Blob", () => fd.append("x", "y", "name"), "TypeError");
  const req = new Request("http://h/", { method: "POST", body: fd });
  const ct = req.headers.get("content-type");
  eq("multipart type", ct.startsWith("multipart/form-data; boundary="), true);
  const back = await req.formData();
  eq("multipart round trip", [back.get("a"), back.get("b"), back.get("f").name, back.get("f").type, await back.get("f").text()], ["3", "x\r\ny", "blob", "text/plain;charset=utf-8", "content"]);
  const body = "--XX\r\nContent-Disposition: form-data; name=\"k\"\r\n\r\nv\r\n--XX\r\nContent-Disposition: form-data; name=\"up\"; filename=\"u.txt\"\r\nContent-Type: text/csv\r\n\r\n1,2\r\n--XX--\r\n";
  const parsed = await new Response(body, { headers: { "content-type": "multipart/form-data; boundary=XX" } }).formData();
  eq("multipart parse", [parsed.get("k"), parsed.get("up").name, parsed.get("up").type, await parsed.get("up").text()], ["v", "u.txt", "text/csv", "1,2"]);
  const ue = await new Response(new URLSearchParams("p=1&q=a+b")).formData();
  eq("urlencoded", [ue.get("p"), ue.get("q")], ["1", "a b"]);
  await rejects("not form data", new Response("x", { headers: { "content-type": "text/plain" } }).formData(), "TypeError");
  eq("urlencoded body type", new Response(new URLSearchParams("a=b")).headers.get("content-type"), "application/x-www-form-urlencoded;charset=UTF-8");
  eq("toStringTag", Object.prototype.toString.call(fd), "[object FormData]");
})();

// A Blob's type where the one a program states is one Bun interns: its canonical spelling, charset and all; and what a
// response over a text prints of its headers (Bun's inspect.test.js and response.test.ts; its MimeType table).
for (const type of ["text/plain", "text/html", "application/json", "application/javascript", "text/css", "application/x-www-form-urlencoded", "application/webassembly", "Text/Plain", "text/plain;charset=latin1", "image/png", "badé"]) {
  console.log(JSON.stringify(type), "->", JSON.stringify(new Blob(["x"], { type }).type), JSON.stringify(new Blob(["x"]).slice(0, 1, type).type));
}
console.log(Bun.inspect(new File(["x"], "a.txt", { type: "text/plain", lastModified: 5 })));

// a multipart body's file keeps the type its part names
const boundary = "b";
const part = `--b\r\nContent-Disposition: form-data; name="f"; filename="a.txt"\r\nContent-Type: text/plain\r\n\r\nhi\r\n--b--\r\n`;
const fd = await new Response(part, { headers: { "content-type": "multipart/form-data; boundary=" + boundary } }).formData();
console.log("a part's type:", fd.get("f").type);

// a response over a text prints no type; one over a Blob does, and one whose headers state a type
const r = new Response("Hello");
console.log(Bun.inspect(r));
const typed = x => Bun.inspect(x).includes('"content-type"');
console.log("its clone:", typed(r.clone()), "a Blob's:", typed(new Response(new Blob(["x"], { type: "text/plain" }))), "Response.json:", typed(Response.json(1)));
const stated = new Response("x", { headers: { a: "b" } });
console.log("with an init's headers:", typed(stated), Bun.inspect(stated).includes('"a": "b"'));
stated.headers.set("content-type", "text/html");
console.log("set by hand:", typed(stated), typed(new Response("x", { headers: { "content-type": "text/plain;charset=utf-8" } })));

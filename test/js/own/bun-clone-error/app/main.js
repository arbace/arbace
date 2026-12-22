// structuredClone's DataCloneError as Bun throws it (queue 689; WebCore's createDOMException and DOMException.cpp's table at
// bun-v1.4.5): a DOMException named DataCloneError, code 25, "The object can not be cloned." for every value it refuses (a
// function, a symbol, a promise, a weak map); its stack's header names it, not a bare "Error"; the uncaught one's report too.
for (const v of [() => 1, Symbol("s"), Promise.resolve(), new WeakMap()]) {
  try {
    structuredClone(v);
    console.log("cloned");
  } catch (e) {
    console.log(e instanceof DOMException, e.name, e.code, JSON.stringify(e.message), String(e));
    console.log(e.stack.split("\n")[0], "|", e.stack.split("\n").length > 1 ? e.stack.split("\n")[1].trim() : "");
  }
}
structuredClone({ f() {} });

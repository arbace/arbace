globalThis.evaluated = (globalThis.evaluated ?? 0) + 1;
module.exports = { count: globalThis.evaluated, url: import.meta.url, path: import.meta.path, file: import.meta.file, self: this === exports };

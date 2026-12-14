// The data loaders' parsers on Arbace's Bun layer (doc/js/SPEC.md §17.2's JS11.4 loaders): the host (go/arbace/js/bun/load.go)
// calls this module's default export with the loader's kind ("yaml", "json5" or "xml"), the file's text (for "xml" its bytes,
// one code unit a byte: the encoding is the document's to pick) and the file's path, and takes the value. An XML error is a
// BuildMessage with the parser's message and its place, as Bun's bundler reports a malformed file; the others a SyntaxError.
// Arbace's own.
import { parseJSON5 } from "arbace:layer/internal/json5";
import { parseYAML } from "arbace:layer/internal/yaml";
import { parseXML, decodeXMLBytes, locate, XMLError } from "arbace:layer/internal/xml";

class BuildMessage extends Error {
  position: any;
  level = "error";
  notes: any[] = [];
  constructor(message: string, position: any) {
    super(message);
    this.position = position;
  }
  get name() {
    return "BuildMessage";
  }
  toString() {
    return "BuildMessage: " + this.message;
  }
}

export default function parse(kind: string, text: string, path: string): any {
  switch (kind) {
    case "yaml":
      return parseYAML(text);
    case "json5":
      return parseJSON5(text);
    case "xml": {
      let decoded = "";
      try {
        decoded = decodeXMLBytes(text);
        return parseXML(decoded);
      } catch (e) {
        if (!(e instanceof XMLError)) throw e;
        const loc = locate(decoded, e.pos);
        throw new BuildMessage(e.deep ? "Nesting is too deep" : e.message, {
          file: path,
          namespace: "file",
          line: loc.line,
          column: loc.column,
          length: 0,
          lineText: loc.lineText,
          offset: loc.offset,
        });
      }
    }
  }
  throw new TypeError("no data loader " + kind);
}

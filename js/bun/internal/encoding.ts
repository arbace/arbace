// Node's encoding names (buffer.md, "Buffers and character encodings"), normalized to the natives' names.
const encodings: any = {
  utf8: "utf8", "utf-8": "utf8", ucs2: "utf16le", "ucs-2": "utf16le", utf16le: "utf16le", "utf-16le": "utf16le",
  latin1: "latin1", binary: "latin1", base64: "base64", base64url: "base64url", hex: "hex", ascii: "ascii",
};

// normalizeEncoding is the encoding's native name (utf8 for none), undefined for a name Node does not know.
export function normalizeEncoding(enc: any): string | undefined {
  if (enc === undefined || enc === null || enc === "") return "utf8";
  return encodings[String(enc).toLowerCase()];
}

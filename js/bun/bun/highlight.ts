// The syntax highlighter of Bun's error printer (doc/js/SPEC.md §17.2, JS11.4): JavaScript source colored by a quick scan, not
// a parse, as the printer colors the source line of an error (bun:internal-for-testing's highlightJavaScript), and its
// redacting form for the lines of configuration files (npmrc's keys and URLs' userinfo masked with "*"). The scan is
// total: an unterminated string, template or comment, a trailing backslash, an empty interpolation each end at the end of
// the text. Colors: keywords magenta, literals and numbers orange, strings green, comments gray, the type names blue.
// Arbace's own, from the tests' statements and Bun's documented colors.

const reset = "\x1b[0m";
const magenta = "\x1b[35m";
const blue = "\x1b[34m";
const orange = "\x1b[33m";
const green = "\x1b[32m";
const gray = "\x1b[90m";

const keywords = new Set(
  (
    "abstract as async await break case catch class const continue debugger default delete do else enum export extends " +
    "finally for function if implements import in instanceof interface let new package private protected public return " +
    "static super switch this throw try type typeof var void while with yield declare namespace readonly of from"
  ).split(" "),
);
const literals = new Set(["true", "false", "null", "undefined", "NaN", "Infinity"]);
const typeNames = new Set(["string", "number", "boolean", "symbol", "any", "object", "unknown", "never", "bigint"]);
const redactedKeys = new Set(["_auth", "_authToken", "token", "_password", "email"]);

const numberRe = /^(?:0[xX][0-9a-fA-F_]+n?|0[bB][01_]+n?|0[oO][0-7_]+n?|[0-9][0-9_]*(?:\.[0-9_]*)?(?:[eE][+-]?[0-9_]+)?n?|\.[0-9][0-9_]*(?:[eE][+-]?[0-9_]+)?n?)/;
const identStart = /[A-Za-z_$\u0080-￿]/;
const identPart = /[A-Za-z0-9_$\u0080-￿]/;

// maskUserinfo: in a string's text, the userinfo of every URL (scheme://USER@host) replaced by "*"s, character for
// character: the authority ends at a space, "/", "?" or "#"; the userinfo ends at the last "@" of the authority; an ssh
// account without a ":" is a name, not a secret
function maskUserinfo(s: string): string {
  return s.replace(/([A-Za-z][A-Za-z0-9+.\-]*):\/\/([^\s\/?#]*)/g, (all, scheme: string, authority: string) => {
    const at = authority.lastIndexOf("@");
    if (at < 0) return all;
    const info = authority.slice(0, at);
    if (/(^|\+)ssh$/i.test(scheme) && !info.includes(":")) return all;
    return scheme + "://" + "*".repeat(info.length) + authority.slice(at);
  });
}

function highlight(text: string, redact: boolean): string {
  const n = text.length;
  let i = 0;
  // the value after a redacted key is masked whole: set by the key, cleared by the next token that is not a separator
  let maskNext = false;

  function str(quote: string): string {
    // a quoted string to its closing quote, the end of the line or the end of the text
    let j = i + 1;
    while (j < n && text[j] !== quote && text[j] !== "\n") {
      if (text[j] === "\\") j++;
      j++;
    }
    if (j < n && text[j] === quote) j++;
    if (j > n) j = n;
    const raw = text.slice(i, j);
    i = j;
    let body = raw;
    if (redact) {
      if (maskNext) {
        const closed = raw.length > 1 && raw.endsWith(quote);
        body = quote + "*".repeat(Math.max(0, raw.length - (closed ? 2 : 1))) + (closed ? quote : "");
      } else body = maskUserinfo(raw);
    }
    maskNext = false;
    return green + body + reset;
  }

  // template: from the backtick, pieces green, each ${...} highlighted as code, to the closing backtick or the end
  function template(): string {
    let out = green + "`";
    i++;
    for (;;) {
      if (i >= n) return out + reset;
      const c = text[i];
      if (c === "\\") {
        out += text.slice(i, i + 2);
        i += 2;
      } else if (c === "`") {
        i++;
        return out + "`" + reset;
      } else if (c === "$" && text[i + 1] === "{") {
        out += "${" + reset;
        i += 2;
        out += code(true);
        out += green;
        if (i < n && text[i] === "}") {
          out += "}";
          i++;
        }
      } else {
        out += redact ? maskUserinfoAt(i) : c;
        if (!redact) i++;
      }
    }
  }

  // the text of a template piece with userinfo masked, one character taken (the mask works on strings, so the template
  // piece is masked as the part up to the next "$", "`" or "\\")
  function maskUserinfoAt(from: number): string {
    let j = from;
    while (j < n && text[j] !== "`" && text[j] !== "\\" && !(text[j] === "$" && text[j + 1] === "{")) j++;
    if (j === from) j = from + 1;
    const piece = text.slice(from, j);
    i = j;
    return maskUserinfo(piece);
  }

  // code: tokens to the end of the text or, inside an interpolation, to the "}" that closes it (left unread)
  function code(inTemplate: boolean): string {
    let out = "";
    let depth = 0;
    while (i < n) {
      const c = text[i];
      if (c === "}" && inTemplate && depth === 0) return out;
      if (c === "{") depth++;
      else if (c === "}") depth--;
      if (c === '"' || c === "'") {
        out += str(c);
      } else if (c === "`") {
        maskNext = false;
        out += template();
      } else if (c === "/" && text[i + 1] === "/") {
        let j = text.indexOf("\n", i);
        if (j < 0) j = n;
        out += gray + text.slice(i, j) + reset;
        i = j;
      } else if (c === "/" && text[i + 1] === "*") {
        let j = text.indexOf("*/", i + 2);
        j = j < 0 ? n : j + 2;
        out += gray + text.slice(i, j) + reset;
        i = j;
      } else if ((c >= "0" && c <= "9") || (c === "." && text[i + 1] >= "0" && text[i + 1] <= "9")) {
        const m = numberRe.exec(text.slice(i, i + 200))!;
        out += orange + m[0] + reset;
        i += m[0].length;
        maskNext = false;
      } else if (identStart.test(c)) {
        let j = i + 1;
        while (j < n && identPart.test(text[j])) j++;
        const w = text.slice(i, j);
        i = j;
        if (redact && maskNext) {
          maskNext = false;
          out += "*".repeat(w.length);
        } else if (literals.has(w)) out += orange + w + reset;
        else if (keywords.has(w)) out += magenta + w + reset;
        else if (typeNames.has(w)) out += blue + w + reset;
        else {
          out += w;
          if (redact && redactedKeys.has(w)) maskNext = true;
        }
      } else if (maskNext && redact && c !== " " && c !== "\t" && c !== "=" && c !== ":") {
        // an unquoted value: to the end of the line
        let j = text.indexOf("\n", i);
        if (j < 0) j = n;
        out += "*".repeat(j - i);
        i = j;
        maskNext = false;
      } else {
        if (c === "\n") maskNext = false;
        out += c;
        i++;
      }
    }
    return out;
  }

  return code(false);
}

export function highlightJavaScript(text: any): string {
  return highlight(String(text), false);
}

export function highlightJavaScriptRedacted(text: any): string {
  return highlight(String(text), true);
}

export default { highlightJavaScript, highlightJavaScriptRedacted };

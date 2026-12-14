// tokenize below follows Node's lib/internal/util/parse_args/parse_args.js (argsToTokens) (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// node:util's parseArgs (doc/js/SPEC.md §17.2's JS10.12), as Node's documentation states it (util.md, "util.parseArgs"):
// the arguments split into tokens (long options with and without an inline value, lone short options, short option groups,
// a short option with its value, the option terminator, positionals), then checked (strict: unknown options, a string option
// without a value, a boolean option with one, an ambiguous value; positionals only when allowed) and stored (multiple options
// collected, --no-NAME as false with allowNegative, the defaults last). The config's flags read as the config's own properties,
// an absent or null one its default. The rest is Arbace's own, from the documentation.
import { argType, argValue, nodeError } from "arbace:layer/internal/errors";

const own = (o: any, k: string) => (Object.hasOwn(o, k) ? o[k] : undefined);

function validateBoolean(v: any, name: string): void {
  if (typeof v !== "boolean") throw argType(name, "of type boolean", v);
}

function validateObject(v: any, name: string): void {
  if (v === null || typeof v !== "object" || Array.isArray(v)) throw argType(name, "of type object", v);
}

function validateArray(v: any, name: string): void {
  if (!Array.isArray(v)) throw argType(name, "an instance of Array", v);
}

function validateString(v: any, name: string): void {
  if (typeof v !== "string") throw argType(name, "of type string", v);
}

function propValue(name: string, v: any, reason: string): any {
  const e = argValue(name, v, reason);
  e.message = e.message.replace("The argument '", "The property '");
  return e;
}

function optionValueError(message: string): any {
  return nodeError(TypeError, "ERR_PARSE_ARGS_INVALID_OPTION_VALUE", message);
}

type Token = { kind: string; [k: string]: any };

function longForShort(short: string, options: any): string {
  for (const name of Object.keys(options)) {
    if (own(options[name], "short") === short) return name;
  }
  return short;
}

const typeOf = (options: any, name: string) => (Object.hasOwn(options, name) ? own(options[name], "type") : undefined);

function tokenize(args: string[], options: any): Token[] {
  const tokens: Token[] = [];
  const rest = args.slice();
  let index = -1;
  let groupCount = 0;
  while (rest.length > 0) {
    const arg = rest.shift()!;
    const next = rest[0];
    if (groupCount > 0) groupCount--;
    else index++;
    if (arg === "--") {
      tokens.push({ kind: "option-terminator", index });
      for (const p of rest) tokens.push({ kind: "positional", index: ++index, value: p });
      break;
    }
    if (arg.length === 2 && arg[0] === "-" && arg[1] !== "-") {
      // a lone short option
      const name = longForShort(arg[1], options);
      let value: any;
      let inlineValue: any;
      if (typeOf(options, name) === "string" && next != null) {
        value = rest.shift();
        inlineValue = false;
      }
      tokens.push({ kind: "option", name, rawName: arg, index, value, inlineValue });
      if (value != null) ++index;
      continue;
    }
    if (arg.length > 2 && arg[0] === "-" && arg[1] !== "-") {
      const first = longForShort(arg[1], options);
      if (typeOf(options, first) !== "string") {
        // a short option group
        const expanded: string[] = [];
        for (let i = 1; i < arg.length; i++) {
          const name = longForShort(arg[i], options);
          if (typeOf(options, name) !== "string" || i === arg.length - 1) expanded.push("-" + arg[i]);
          else {
            expanded.push("-" + arg.slice(i));
            break;
          }
        }
        rest.unshift(...expanded);
        groupCount = expanded.length;
        continue;
      }
      // a short option and its value
      tokens.push({ kind: "option", name: first, rawName: "-" + arg[1], index, value: arg.slice(2), inlineValue: true });
      continue;
    }
    if (arg.length > 2 && arg.startsWith("--") && !arg.includes("=")) {
      // a lone long option
      const name = arg.slice(2);
      let value: any;
      let inlineValue: any;
      if (typeOf(options, name) === "string" && next != null) {
        value = rest.shift();
        inlineValue = false;
      }
      tokens.push({ kind: "option", name, rawName: arg, index, value, inlineValue });
      if (value != null) ++index;
      continue;
    }
    if (arg.length > 2 && arg.startsWith("--") && arg.includes("=")) {
      const eq = arg.indexOf("=");
      const name = arg.slice(2, eq);
      tokens.push({ kind: "option", name, rawName: arg.slice(0, eq), index, value: arg.slice(eq + 1), inlineValue: true });
      continue;
    }
    tokens.push({ kind: "positional", index, value: arg });
  }
  return tokens;
}

export function parseArgs(config: any = { __proto__: null }): any {
  validateObject(config, "config");
  const args = own(config, "args") ?? (globalThis as any).process?.argv?.slice(2) ?? [];
  const strict = own(config, "strict") ?? true;
  const allowPositionals = own(config, "allowPositionals") ?? !strict;
  const returnTokens = own(config, "tokens") ?? false;
  const allowNegative = own(config, "allowNegative") ?? false;
  const options = own(config, "options") ?? { __proto__: null };
  validateArray(args, "args");
  validateBoolean(strict, "strict");
  validateBoolean(allowPositionals, "allowPositionals");
  validateBoolean(returnTokens, "tokens");
  validateBoolean(allowNegative, "allowNegative");
  validateObject(options, "options");
  for (const [name, oc] of Object.entries(options)) {
    validateObject(oc, "options." + name);
    const type = own(oc, "type");
    if (type !== "string" && type !== "boolean") {
      throw nodeError(TypeError, "ERR_INVALID_ARG_TYPE",
        'The "options.' + name + ".type\" property must be one of: 'string', 'boolean'. Received " +
          (typeof type === "string" ? "'" + type + "'" : String(type)));
    }
    if (Object.hasOwn(oc, "short")) {
      const s = (oc as any).short;
      validateString(s, "options." + name + ".short");
      if (s.length !== 1) throw propValue("options." + name + ".short", s, "must be a single character");
    }
    const multiple = own(oc, "multiple");
    if (Object.hasOwn(oc, "multiple")) validateBoolean(multiple, "options." + name + ".multiple");
    const dflt = own(oc, "default");
    if (dflt !== undefined) {
      const dn = "options." + name + ".default";
      const one = type === "string" ? validateString : validateBoolean;
      if (multiple) {
        validateArray(dflt, dn);
        for (let i = 0; i < dflt.length; i++) one(dflt[i], dn + "[" + i + "]");
      } else one(dflt, dn);
    }
  }

  const tokens = tokenize(args, options);
  const result: any = { values: { __proto__: null }, positionals: [] };
  if (returnTokens) result.tokens = tokens;

  for (const token of tokens) {
    if (token.kind === "option") {
      let name: string = token.name;
      let negated = false;
      if (allowNegative && name.startsWith("no-")) {
        const base = name.slice(3);
        if (!strict || typeOf(options, base) === "boolean" || base === "") {
          name = base;
          negated = true;
        }
      }
      if (strict) {
        if (!Object.hasOwn(options, name)) {
          let msg = "Unknown option '" + token.rawName + "'";
          if (allowPositionals) {
            msg += ". To specify a positional argument starting with a '-', place it at the end of the command after '--', as in '-- " +
              JSON.stringify(token.rawName) + "'";
          }
          throw nodeError(TypeError, "ERR_PARSE_ARGS_UNKNOWN_OPTION", msg);
        }
        const short = own(options[name], "short");
        const shortAndLong = (short ? "-" + short + ", " : "") + "--" + name;
        const type = own(options[name], "type");
        if (type === "string" && typeof token.value !== "string") {
          throw optionValueError("Option '" + shortAndLong + " <value>' argument missing");
        }
        if (type === "boolean" && token.value != null) {
          throw optionValueError("Option '" + shortAndLong + "' does not take an argument");
        }
        if (type === "string" && !token.inlineValue && typeof token.value === "string" && token.value.length > 1 &&
            token.value[0] === "-") {
          const example = token.rawName.startsWith("--") ? "'--" + name + "=-XYZ'" : "'--" + name + "=-XYZ' or '" + token.rawName + "-XYZ'";
          throw optionValueError("Option '" + shortAndLong + "' argument is ambiguous.\nDid you forget to specify the option argument for '" +
            token.rawName + "'?\nTo specify an option argument starting with a dash use " + example + ".");
        }
      }
      if (name === "__proto__") continue;
      const value = negated ? false : token.value ?? true;
      if (Object.hasOwn(options, name) && own(options[name], "multiple")) {
        if (result.values[name] === undefined) result.values[name] = [];
        result.values[name].push(value);
      } else result.values[name] = value;
    } else if (token.kind === "positional") {
      if (!allowPositionals) {
        throw nodeError(TypeError, "ERR_PARSE_ARGS_UNEXPECTED_POSITIONAL",
          "Unexpected argument '" + token.value + "'. This command does not take positional arguments");
      }
      result.positionals.push(token.value);
    }
  }
  for (const [name, oc] of Object.entries(options)) {
    const d = own(oc, "default");
    if (d !== undefined && name !== "__proto__" && result.values[name] === undefined) result.values[name] = d;
  }
  return result;
}

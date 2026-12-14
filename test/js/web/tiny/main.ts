// The page build's smallest app (doc/js/SPEC.md §10): two TypeScript modules and a vendored JavaScript module the page's
// import map names. It writes two lines to the page's console.
import { shout, type Line } from "./words.ts";
import { greet } from "greet";

const out = document.getElementById("console") as HTMLPreElement;
const lines: Line[] = [greet("page"), shout("two modules, one import map")];
for (const l of lines) {
  out.textContent += l + "\n";
  console.log(l);
}

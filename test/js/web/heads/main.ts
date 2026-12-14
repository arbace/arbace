// The strip's heads (doc/js/SPEC.md §9.5; queue 662's review): each statement below starts with a type assertion whose removal
// leaves an object, function or class expression at the head of a statement or of an arrow's body, which would read as a
// block, a declaration or a block body; the strip parenthesizes it (`<unknown>{foo() {}}.foo();` -> `({foo() {}}).foo();`).
// The page check holds jsi's strip and the mirror's equal and reads the printed module back to the same forms.
const out = document.getElementById("console") as HTMLPreElement;
const lines: string[] = [];
const log = (s: unknown): void => { lines.push(String(s)); };

export const N: number = 3;

<unknown>{ foo() { log("an object's method"); } }.foo();
<unknown>function () { log("a function called"); }();
<any>async function () { log("an async function called"); }();
<any>class { static k = log("a class's static field"); }.name;
<any>function (s: TemplateStringsArray) { log("a tag: " + s[0]); }`tagged`;
<any>{ a: 1 }.a++, log("a postfix update in a sequence");
<any>{ b: { c: N } }.b?.c;
<any>{ a: [1, 2] }.a!.length;
const f = () => <any>{ n: N };
const g = () => <any>{ n: N }.n;
log("arrows: " + f().n + " " + g());

for (const l of lines) {
  out.textContent += l + "\n";
  console.log(l);
}

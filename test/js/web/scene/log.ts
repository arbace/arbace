// The page's console: each line into the page's <pre id="console"> and the browser's console.
const pre = document.getElementById("console") as HTMLPreElement | null;

export function log(line: string): void {
  if (pre) {
    pre.textContent += line + "\n";
    pre.scrollTop = pre.scrollHeight;
  }
  console.log(line);
}

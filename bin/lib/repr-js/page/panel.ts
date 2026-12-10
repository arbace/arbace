// The page build's panel (doc/js/SPEC.md §10.4; doc/js/JS-SURVEY.md §11's first pitch). Beside the app, for each of its modules:
// the TypeScript source as typed, its Arbace forms (as read, or as stripped and resolved) and the JavaScript repr/js printed
// from them, the slider's constant marked; and a slider over that constant of the forms. Each of the slider's values is a build
// of its own (bin/js page edits the constant in the forms, strips and prints the app again): the slider reloads the page on the
// build it names, ?v=I. Read, stripped and printed by the page build like the app's modules.

interface Module {
  path: string;
  out: string;
  source: string;
}

interface Slider {
  module: string;
  const: string;
  values: string[];
  dirs: string[];
  own: string;
}

interface Page {
  title: string;
  entry: string;
  modules: Module[];
  slider: Slider | null;
}

interface Forms {
  path: string;
  forms: string;
  js: string;
}

interface Build {
  dir: string;
  modules: Forms[];
}

const params = new URLSearchParams(location.search);

function say(line: string): void {
  const pre = document.getElementById("console");
  if (pre) {
    pre.textContent += line + "\n";
  }
  console.log(line);
}

async function fetched(url: string): Promise<Response> {
  const r = await fetch(url);
  if (!r.ok) {
    throw new Error(`${url}: ${r.status} ${r.statusText}`);
  }
  return r;
}

async function json<T>(url: string): Promise<T> {
  return (await (await fetched(url)).json()) as T;
}

function el<K extends keyof HTMLElementTagNameMap>(tag: K, attrs: Record<string, string> = {}, ...kids: (Node | string)[]): HTMLElementTagNameMap[K] {
  const e = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs)) {
    e.setAttribute(k, v);
  }
  e.append(...kids);
  return e;
}

/** the text, each whole-word occurrence of name marked */
function marked(s: string, name: string | null): Node[] {
  if (!name) {
    return [document.createTextNode(s)];
  }
  const out: Node[] = [];
  let at = 0;
  for (const m of s.matchAll(new RegExp(`\\b${name}\\b`, "g"))) {
    out.push(document.createTextNode(s.slice(at, m.index)), el("mark", {}, m[0]));
    at = m.index! + m[0].length;
  }
  out.push(document.createTextNode(s.slice(at)));
  return out;
}

function column(title: string): [HTMLElement, HTMLPreElement, HTMLElement] {
  const h = el("h2", {}, title);
  const pre = el("pre");
  return [el("div", { class: "col" }, h, pre), pre, h];
}

async function main(): Promise<void> {
  const page = await json<Page>("panel/page.json");
  const slider = page.slider;
  let at = slider ? slider.dirs.indexOf("app") : -1;
  const v = params.get("v");
  if (slider && v !== null && /^[0-9]+$/.test(v) && Number(v) < slider.dirs.length) {
    at = Number(v);
  }
  const dir = slider ? slider.dirs[at] : "app";
  // the app first: it waits for nothing of the panel
  import(`./${dir}/${page.entry}`).catch((e: unknown) => say(`panel: the app: ${e instanceof Error ? e.message : String(e)}`));
  const build = await json<Build>(`panel/${dir.replace("/", "-")}.json`);
  const name = slider ? slider.const : null;

  const panel = el("div", { id: "panel" });
  const toggle = el("button", { id: "toggle", type: "button", title: "the source-and-forms panel (F)" }, "forms");
  const open = (on: boolean): void => {
    panel.classList.toggle("open", on);
    toggle.classList.toggle("on", on);
  };
  toggle.addEventListener("click", () => open(!panel.classList.contains("open")));
  addEventListener("keydown", (e: KeyboardEvent) => {
    if ((e.key === "f" || e.key === "F") && !(e.target instanceof HTMLInputElement)) {
      open(!panel.classList.contains("open"));
    }
  });

  const [srcCol, src] = column("TypeScript, as typed");
  const [formsCol, forms, formsTitle] = column("");
  const [jsCol, js, jsTitle] = column("");
  const files = el("span");
  const which = el("button", { type: "button", title: "the forms as read, or as stripped and resolved" }, "");
  const header = el("header", {}, el("strong", {}, page.title), files, which);

  let current = slider ? slider.module : page.modules[0].path;
  const wanted = params.get("file");
  if (wanted !== null && page.modules.some((m: Module) => m.path === wanted)) {
    current = wanted;
  }
  let stripped = params.get("forms") === "js";

  const show = async (path: string): Promise<void> => {
    current = path;
    const m = page.modules.find((x: Module) => x.path === path)!;
    const f = build.modules.find((x: Forms) => x.path === path)!;
    for (const b of Array.from(files.children)) {
      b.classList.toggle("on", (b as HTMLElement).dataset.path === path);
    }
    which.textContent = stripped ? "forms: JavaScript's" : "forms: TypeScript's";
    formsTitle.textContent = stripped ? `Arbace forms, stripped and resolved (${dir}/${m.out})` : `Arbace forms, as read (${path})`;
    jsTitle.textContent = `JavaScript, printed by repr/js (${dir}/${m.out})`;
    src.replaceChildren(...marked(m.source, name));
    forms.replaceChildren(...marked(stripped ? f.js : f.forms, name));
    js.replaceChildren(...marked(await (await fetched(`${dir}/${m.out}`)).text(), name));
  };
  for (const m of page.modules) {
    const b = el("button", { type: "button" }, m.path);
    b.dataset.path = m.path;
    b.addEventListener("click", () => void show(m.path));
    files.append(b);
  }
  which.addEventListener("click", () => {
    stripped = !stripped;
    void show(current);
  });

  if (slider) {
    const range = el("input", { type: "range", min: "0", max: String(slider.values.length - 1), step: "1", value: String(at) });
    const label = el("span");
    const named = (): void => {
      const value = slider.values[Number(range.value)];
      label.textContent = `${slider.const} = ${value}${value === slider.own ? " (the source's)" : ""} in ${slider.module}'s forms`;
    };
    named();
    range.addEventListener("input", named);
    range.addEventListener("keydown", (e: KeyboardEvent) => e.stopPropagation());
    range.addEventListener("change", () => {
      const q = new URLSearchParams(location.search);
      q.set("v", range.value);
      q.set("panel", "1");
      q.set("file", current);
      q.set("forms", stripped ? "js" : "ts");
      location.search = q.toString();
    });
    header.append(range, label);
  }

  panel.append(header, el("div", { class: "cols" }, srcCol, formsCol, jsCol));
  document.body.append(panel, toggle);
  open(params.get("panel") === "1");
  await show(current);
}

main().catch((e: unknown) => say(`panel: ${e instanceof Error ? e.message : String(e)}`));

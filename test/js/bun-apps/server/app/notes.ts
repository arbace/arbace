// The notes server's store and validation (doc/js/SPEC.md §17.2's JS10.10): Arbace's own TypeScript, an in-memory store a
// user's app would keep behind its routes.
export interface Note {
  id: number;
  title: string;
  body: string;
  tags: string[];
}

export class Notes {
  private next = 1;
  private readonly byId = new Map<number, Note>();

  add(title: string, body: string, tags: string[]): Note {
    const note = { id: this.next++, title, body, tags };
    this.byId.set(note.id, note);
    return note;
  }

  get(id: number): Note | undefined {
    return this.byId.get(id);
  }

  remove(id: number): boolean {
    return this.byId.delete(id);
  }

  list(tag?: string): Note[] {
    const all = [...this.byId.values()];
    return tag === undefined ? all : all.filter(n => n.tags.includes(tag));
  }
}

// parseNote is a posted note's fields checked, or the reason it is refused.
export function parseNote(body: unknown): { title: string; body: string; tags: string[] } | string {
  if (typeof body !== "object" || body === null || Array.isArray(body)) return "a JSON object";
  const { title, body: text, tags = [] } = body as Record<string, unknown>;
  if (typeof title !== "string" || title.trim() === "") return "a title";
  if (typeof text !== "string") return "a body";
  if (!Array.isArray(tags) || !tags.every(t => typeof t === "string")) return "tags as strings";
  return { title: title.trim(), body: text, tags: tags as string[] };
}

class TSError extends Error {
  constructor(message: string) {
    super(message);
    this.name = "TSError";
  }
}
export function tsError(): Error { return new Error("in typescript"); }
export function tsNamed(): Error { return new TSError("derived in typescript"); }
export function tsThrown(): Error { try { throw new Error("thrown in typescript"); } catch (e) { return e as Error; } }
export function tsArgument(): Error { return ((e: Error) => e)(new Error("an argument in typescript")); }

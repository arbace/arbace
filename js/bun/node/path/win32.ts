// node:path/win32: node:path's Windows functions.
import path from "node:path";
const w = path.win32;
export default w;
export const { sep, delimiter, normalize, join, resolve, isAbsolute, relative, toNamespacedPath, dirname, basename, extname, format, parse, matchesGlob, posix, win32 } = w;

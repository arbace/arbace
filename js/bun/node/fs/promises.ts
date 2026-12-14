// node:fs/promises: node:fs's promise forms.
import { promises } from "node:fs";
export const {
  access, stat, lstat, readFile, writeFile, appendFile, readdir, mkdir, rm, rmdir, unlink, rename, copyFile, cp,
  realpath, readlink, symlink, chmod, lchmod, chown, lchown, truncate, utimes, lutimes, mkdtemp, opendir, open, watch,
  constants, FileHandle, glob,
} = promises;
export default promises;

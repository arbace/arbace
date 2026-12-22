// fs: Go's os and syscall packages over every member of Node's fs and process that Go's js/wasm port calls (syscall/fs_js.go):
// what each call answers and what the file system then holds. The argument is an empty writable directory, the working
// directory too. No build tag and no syscall/js: the same program built for the host's linux by the pinned Go is the row's judge
// (bin/jsi shim --record-fs; run again by --check: Node's fs is the host's system calls), so a line prints only what both must say: a path without
// the directory, an errno by its name, whole seconds. It holds for root and for another user: only chown differs, and its lines
// say whether the owner is what the caller's right gives (root: the owner asked; another: EPERM and the owner kept). The exit
// status is 7.
package main

import (
	"errors"
	"fmt"
	"io"
	"os"
	"strings"
	"syscall"
	"time"
)

var dir string

var errnos = []struct {
	e syscall.Errno
	n string
}{{syscall.ENOENT, "ENOENT"}, {syscall.EEXIST, "EEXIST"}, {syscall.ENOTDIR, "ENOTDIR"}, {syscall.EISDIR, "EISDIR"}, {syscall.ENOTEMPTY, "ENOTEMPTY"},
	{syscall.EBADF, "EBADF"}, {syscall.EINVAL, "EINVAL"}, {syscall.ELOOP, "ELOOP"}, {syscall.EPERM, "EPERM"}, {syscall.EACCES, "EACCES"}, {syscall.ENOSYS, "ENOSYS"}}

// e is an error's errno's name.
func e(err error) string {
	if err == nil {
		return "ok"
	}
	for _, x := range errnos {
		if errors.Is(err, x.e) {
			return x.n
		}
	}
	return "error " + strings.ReplaceAll(err.Error(), dir, "D")
}

func p(name string) string { return dir + "/" + name }

func read(name string) string {
	b, err := os.ReadFile(p(name))
	if err != nil {
		return e(err)
	}
	return fmt.Sprintf("%q", b)
}

func write(name, text string) {
	if err := os.WriteFile(p(name), []byte(text), 0o644); err != nil {
		fmt.Println("write", name, e(err))
	}
}

func mode(name string) string {
	st, err := os.Lstat(p(name))
	if err != nil {
		return e(err)
	}
	return st.Mode().String()
}

func sys(name string) *syscall.Stat_t {
	st, err := os.Lstat(p(name))
	if err != nil {
		fmt.Println("lstat", name, e(err))
		return &syscall.Stat_t{}
	}
	return st.Sys().(*syscall.Stat_t)
}

func cwd() string {
	wd, err := os.Getwd()
	if err != nil {
		return e(err)
	}
	return strings.Replace(wd, dir, "D", 1)
}

func open() {
	fmt.Println("== open")
	write("a", "abcdef")
	_, err := os.OpenFile(p("a"), os.O_CREATE|os.O_EXCL|os.O_WRONLY, 0o644)
	fmt.Println("excl on a file:", e(err), read("a"))
	f, err := os.OpenFile(p("new"), os.O_CREATE|os.O_EXCL|os.O_WRONLY, 0o600)
	fmt.Println("excl on none:", e(err), mode("new"))
	f.Close()
	f, _ = os.OpenFile(p("suid"), os.O_CREATE|os.O_WRONLY, 0o700|os.ModeSetuid)
	f.Close()
	fmt.Println("created setuid:", mode("suid"))
	f, err = os.OpenFile(p("a"), os.O_WRONLY|os.O_TRUNC, 0)
	fmt.Println("trunc:", e(err), read("a"))
	f.Close()
	_, err = syscall.Open(p("a"), syscall.O_RDONLY|syscall.O_DIRECTORY, 0)
	fmt.Println("a file as a directory:", e(err))
	_, err = os.Open(p("none"))
	fmt.Println("absent:", e(err))
	_, err = os.Open(p("a/b"))
	fmt.Println("under a file:", e(err))
	_, err = os.Stat(p("a/"))
	fmt.Println("a file with a slash:", e(err))
	_, err = os.OpenFile(dir, os.O_WRONLY, 0)
	fmt.Println("a directory for writing:", e(err))
	_, err = os.ReadFile(dir)
	fmt.Println("a directory read:", e(err))
}

func descriptors() {
	fmt.Println("== descriptors")
	write("a", "abcdef")
	f, _ := os.OpenFile(p("a"), os.O_RDWR, 0)
	n, err := f.WriteAt([]byte("X"), 2)
	fmt.Println("pwrite:", n, e(err), read("a"))
	b := make([]byte, 3)
	n, err = f.ReadAt(b, 1)
	fmt.Printf("pread: %d %s %q\n", n, e(err), b)
	n, _ = f.Read(b)
	fmt.Printf("read after pread: %d %q\n", n, b)
	f.Write([]byte("YZ"))
	fmt.Println("write after read:", read("a"))
	n, err = f.ReadAt(b, 100)
	fmt.Println("pread past the end:", n, err == io.EOF)
	fmt.Println("ftruncate 2:", e(f.Truncate(2)), read("a"))
	fmt.Println("ftruncate 5:", e(f.Truncate(5)), read("a"))
	fmt.Println("ftruncate -1:", e(syscall.Ftruncate(int(f.Fd()), -1)))
	fmt.Println("fsync:", e(f.Sync()))
	fmt.Println("fchmod:", e(f.Chmod(0o640)), mode("a"))
	st, err := f.Stat()
	fmt.Println("fstat:", st.Size(), st.Mode(), e(err))
	f.Close()
	f, _ = os.Open(p("a"))
	_, err = f.Write([]byte("Q"))
	fmt.Println("write to a read descriptor:", e(err), read("a"))
	fmt.Println("ftruncate a read descriptor:", e(f.Truncate(0)), read("a"))
	fmt.Println("fchmod a read descriptor:", e(f.Chmod(0o600)), mode("a"))
	f.Close()
	f, _ = os.OpenFile(p("a"), os.O_WRONLY, 0)
	_, err = f.Read(b)
	fmt.Println("read a write descriptor:", e(err))
	f.Close()
	write("log", "one ")
	f, _ = os.OpenFile(p("log"), os.O_APPEND|os.O_WRONLY, 0)
	f.Write([]byte("two "))
	f.Seek(0, io.SeekStart)
	_, err = f.Write([]byte("three"))
	fmt.Println("append after a seek:", e(err), read("log"))
	f.Close()
	fd, _ := syscall.Open(p("a"), syscall.O_RDWR, 0)
	fmt.Println("close:", e(syscall.Close(fd)))
	fmt.Println("closed: close", e(syscall.Close(fd)), "fsync", e(syscall.Fsync(fd)), "ftruncate", e(syscall.Ftruncate(fd, 0)), "fchmod", e(syscall.Fchmod(fd, 0)),
		"fchown", e(syscall.Fchown(fd, -1, -1)), "fstat", e(syscall.Fstat(fd, new(syscall.Stat_t))))
}

func modes() {
	fmt.Println("== modes and times")
	write("m", "123")
	for _, m := range []os.FileMode{0o600, 0o755, 0o4755, 0} {
		mm := m & 0o777
		if m&0o4000 != 0 {
			mm |= os.ModeSetuid
		}
		fmt.Printf("chmod %04o: %s %s\n", uint32(m), e(os.Chmod(p("m"), mm)), mode("m"))
	}
	os.Mkdir(p("sticky"), 0o700|os.ModeSticky)
	fmt.Println("mkdir sticky:", mode("sticky"))
	fmt.Println("chmod sticky:", e(os.Chmod(p("sticky"), 0o711|os.ModeSticky)), mode("sticky"))
	fmt.Println("chmod absent:", e(os.Chmod(p("none"), 0o600)))
	os.Chmod(p("m"), 0o600)
	at, mt := time.Unix(1000000000, 0), time.Date(2020, 1, 2, 3, 4, 5, 0, time.UTC)
	fmt.Println("utimes:", e(os.Chtimes(p("m"), at, mt)))
	st, _ := os.Stat(p("m"))
	fmt.Println("mtime:", st.ModTime().UTC().Format(time.RFC3339Nano))
	fmt.Println("utimes absent:", e(os.Chtimes(p("none"), at, mt)))
	fmt.Println("truncate 1:", e(os.Truncate(p("m"), 1)), read("m"))
	fmt.Println("truncate 3:", e(os.Truncate(p("m"), 3)), read("m"))
	fmt.Println("truncate -1:", e(os.Truncate(p("m"), -1)), read("m"))
	fmt.Println("truncate absent:", e(os.Truncate(p("none"), 0)))
	fmt.Println("truncate a directory:", e(os.Truncate(p("sticky"), 0)))
}

func links() {
	fmt.Println("== links")
	write("t", "target")
	os.Mkdir(p("d1"), 0o755)
	os.Mkdir(p("d1/d2"), 0o755)
	write("d1/x", "d1's x")
	write("x", "D's x")
	fmt.Println("link:", e(os.Link(p("t"), p("hard"))), uint64(sys("t").Nlink), sys("t").Ino == sys("hard").Ino, sys("t").Ino == sys("x").Ino)
	write("hard", "through the hard link")
	fmt.Println("one file:", read("t"))
	fmt.Println("link onto a file:", e(os.Link(p("t"), p("x"))), "of none:", e(os.Link(p("none"), p("y"))), "of a directory:", e(os.Link(p("d1"), p("y"))))
	fmt.Println("symlink:", e(os.Symlink("t", p("rel"))), e(os.Symlink(p("t"), p("abs"))), e(os.Symlink("nowhere", p("dangling"))), e(os.Symlink("d1/d2", p("ld"))))
	fmt.Println("symlink onto a file:", e(os.Symlink("t", p("x"))))
	for _, l := range []string{"rel", "abs", "dangling", "ld", "t", "none"} {
		s, err := os.Readlink(p(l))
		fmt.Println("readlink", l+":", strings.Replace(s, dir, "D", 1), e(err), mode(l))
	}
	fmt.Println("read through:", read("rel"), read("abs"), read("dangling"))
	_, err := os.Lstat(p("ld/"))
	fmt.Println("lstat a link with a slash:", e(err))
	fmt.Println("parent of a linked directory:", read("ld/../x"))
	write("abs", "written through")
	fmt.Println("write through:", read("t"), mode("abs"))
	_, err = os.OpenFile(p("dangling"), os.O_CREATE|os.O_EXCL|os.O_WRONLY, 0o644)
	fmt.Println("excl on a dangling link:", e(err), read("nowhere"))
	write("dangling", "made")
	fmt.Println("create through a dangling link:", read("nowhere"))
	os.Symlink("loop2", p("loop1"))
	os.Symlink("loop1", p("loop2"))
	fmt.Println("a loop:", read("loop1"))
	fmt.Println("chmod through:", e(os.Chmod(p("abs"), 0o604)), mode("t"))
	fmt.Println("unlink a link:", e(os.Remove(p("abs"))), read("t"), read("abs"))
	fmt.Println("rmdir a link:", e(syscall.Rmdir(p("ld"))))
}

func dirs() {
	fmt.Println("== directories")
	fmt.Println("mkdir:", e(os.Mkdir(p("full"), 0o700)), mode("full"))
	fmt.Println("mkdir again:", e(os.Mkdir(p("full"), 0o700)), "under none:", e(os.Mkdir(p("none/x"), 0o700)), "under a file:", e(os.Mkdir(p("t/x"), 0o700)))
	write("full/b", "")
	write("full/a", "")
	os.Mkdir(p("full/c"), 0o700)
	os.Symlink("a", p("full/d"))
	es, err := os.ReadDir(p("full"))
	for _, x := range es {
		fmt.Print(x.Name(), " ", x.Type(), "; ")
	}
	fmt.Println("readdir", e(err))
	_, err = os.ReadDir(p("none"))
	fmt.Println("readdir absent:", e(err))
	fmt.Println("rmdir full:", e(syscall.Rmdir(p("full"))), mode("full"), "a file:", e(syscall.Rmdir(p("t"))), "absent:", e(syscall.Rmdir(p("none"))))
	fmt.Println("unlink a directory:", e(syscall.Unlink(p("full"))), "absent:", e(syscall.Unlink(p("none"))))
	fmt.Println("rename:", e(os.Rename(p("full/a"), p("full/z"))), read("full/a"), read("full/z"))
	fmt.Println("rename over a file:", e(os.Rename(p("x"), p("t"))), read("t"), read("x"))
	os.Mkdir(p("empty"), 0o700)
	fmt.Println("rename a directory onto a full one:", e(syscall.Rename(p("empty"), p("full"))), "onto an empty one:", e(syscall.Rename(p("full"), p("empty"))), mode("full"), mode("empty/z"))
	fmt.Println("rename absent:", e(os.Rename(p("none"), p("y"))))
	fmt.Println("rmdir:", e(syscall.Rmdir(p("empty/c"))), mode("empty/c"))
}

func process() {
	fmt.Println("== process")
	os.Mkdir(p("w"), 0o755)
	os.Mkdir(p("w/in"), 0o755)
	os.Symlink(p("w/in"), p("lw"))
	fmt.Println("cwd:", cwd())
	fmt.Println("chdir:", e(os.Chdir(p("w"))), cwd())
	os.WriteFile("rel", []byte("relative"), 0o644)
	fmt.Println("a relative path:", read("w/rel"))
	fmt.Println("chdir relative:", e(os.Chdir("in")), cwd())
	fmt.Println("chdir up:", e(os.Chdir("../..")), cwd())
	fmt.Println("chdir through a link:", e(os.Chdir("lw")), cwd())
	fmt.Println("chdir absent:", e(os.Chdir("none")), "to a file:", e(os.Chdir(p("w/rel"))), cwd())
	d, _ := os.Open(p("w"))
	fmt.Println("fchdir:", e(d.Chdir()), cwd())
	os.Chdir(dir)
	_, set := os.LookupEnv("ARBACE_FS_ABSENT")
	fmt.Println("args:", len(os.Args), "an absent variable:", set, "the temporary directory:", os.TempDir())
	b, err := io.ReadAll(os.Stdin)
	fmt.Println("standard input:", len(b), e(err))
}

// owned: after a chown answered err, name's owner is what the caller's right gives.
func owned(name string, err error, was, uid, gid uint32) bool {
	st := sys(name)
	if was == 0 {
		return err == nil && st.Uid == uid && st.Gid == gid
	}
	return errors.Is(err, syscall.EPERM) && st.Uid == was
}

func owners() {
	fmt.Println("== owners")
	write("o", "")
	os.Symlink("o", p("lo"))
	was := sys("o").Uid
	fmt.Println("chown -1 -1:", e(os.Chown(p("o"), -1, -1)), sys("o").Uid == was)
	fmt.Println("chown:", owned("o", os.Chown(p("o"), 4242, 4243), was, 4242, 4243))
	fmt.Println("through a link:", owned("o", os.Chown(p("lo"), 4244, 4245), was, 4244, 4245), "the link's own:", sys("lo").Uid == was)
	fmt.Println("lchown:", owned("lo", os.Lchown(p("lo"), 4246, 4247), was, 4246, 4247), "the file's own:", sys("o").Uid != 4246)
	f, _ := os.Open(p("o"))
	fmt.Println("fchown:", owned("o", f.Chown(4248, 4249), was, 4248, 4249))
	f.Close()
	fmt.Println("chown absent:", e(os.Chown(p("none"), -1, -1)), "lchown absent:", e(os.Lchown(p("none"), -1, -1)))
}

func main() {
	dir = os.Args[1]
	open()
	descriptors()
	modes()
	links()
	dirs()
	process()
	owners()
	os.Exit(7)
}

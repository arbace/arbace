// a64i's Go program (rv64i's test/asm/rv64i-go/fileops, the same source: RV7, the Linux layer's fixes, review 612 F3): os's calls through fchmod, fchown, fchdir, truncate, statfs
// and fstatfs, which the table lacked (ENOSYS before the fix).
package main

import (
	"fmt"
	"os"
	"path/filepath"
	"syscall"
)

func main() {
	dir, err := os.MkdirTemp(".", "fileops")
	if err != nil {
		panic(err)
	}
	defer os.RemoveAll(dir)
	p := filepath.Join(dir, "f")
	f, err := os.Create(p)
	if err != nil {
		panic(err)
	}
	f.Write([]byte("hello, world"))
	fmt.Println("chmod:", f.Chmod(0640))
	fi, _ := os.Stat(p)
	fmt.Printf("mode: %o\n", fi.Mode().Perm())
	fmt.Println("chown:", f.Chown(os.Getuid(), os.Getgid()))
	fmt.Println("truncate:", os.Truncate(p, 5))
	fi, _ = os.Stat(p)
	fmt.Println("size:", fi.Size())
	fmt.Println("truncate of a directory:", os.Truncate(dir, 0) != nil)
	var st, st2 syscall.Statfs_t
	fmt.Println("statfs:", syscall.Statfs(dir, &st), st.Bsize > 0, st.Blocks > 0, st.Namelen > 0)
	fmt.Println("fstatfs:", syscall.Fstatfs(int(f.Fd()), &st2), st2.Type == st.Type, st2.Bsize == st.Bsize)
	fmt.Println("statfs of nothing:", syscall.Statfs(filepath.Join(dir, "none"), &st))
	f.Close()
	wd0, _ := os.Getwd()
	d, err := os.Open(dir)
	if err != nil {
		panic(err)
	}
	fmt.Println("fchdir:", d.Chdir())
	wd, _ := os.Getwd()
	fmt.Println("in the directory:", filepath.Base(wd) == filepath.Base(dir))
	_, err = os.Stat("f")
	fmt.Println("its file seen:", err)
	fmt.Println("chdir back:", os.Chdir(wd0))
	fmt.Println("fchdir of a file:", func() error { g, _ := os.Open(p); defer g.Close(); return g.Chdir() }() != nil)
}

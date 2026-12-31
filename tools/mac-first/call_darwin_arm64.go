package main

import (
	"runtime"
	"sync"
	"syscall"
	"unsafe"
)

// Three functions of libSystem, bound by the linker as crypto/x509/internal/macos and golang.org/x/sys/unix bind theirs, without cgo; everything
// else is looked up by its name while the program runs, so that a name that this macOS lacks is a line in the report.

//go:cgo_import_dynamic libc_dlopen dlopen "/usr/lib/libSystem.B.dylib"
//go:cgo_import_dynamic libc_dlsym dlsym "/usr/lib/libSystem.B.dylib"
//go:cgo_import_dynamic libc_dlerror dlerror "/usr/lib/libSystem.B.dylib"

var dlopenAddr, dlsymAddr, dlerrorAddr uintptr

// syscall6X calls a C function on the thread's own stack, with the scheduler told that it may take long.
//
//go:linkname syscall6X syscall.syscall6X
func syscall6X(fn, a1, a2, a3, a4, a5, a6 uintptr) (r1, r2 uintptr, err syscall.Errno)

const framework = "/System/Library/Frameworks/Hypervisor.framework/Hypervisor"

type library struct {
	handle uintptr
	lock   sync.Mutex // the watch asks from a thread of its own
	found  map[string]uintptr
	text   [128]byte // a C string for dlopen and dlsym: part of a package variable, so it stays where it is
}

var lib = library{found: map[string]uintptr{}}

func init() { api = &lib }

func (l *library) cstr(s string) uintptr {
	if len(s) >= len(l.text) {
		panic("a name too long: " + s)
	}
	clear(l.text[:])
	copy(l.text[:], s)
	return uintptr(unsafe.Pointer(&l.text[0]))
}

func (l *library) open() string {
	runtime.LockOSThread() // dlerror is a thread's own
	defer runtime.UnlockOSThread()
	l.lock.Lock()
	defer l.lock.Unlock()
	l.handle, _, _ = syscall6X(dlopenAddr, l.cstr(framework), 2, 0, 0, 0, 0) // RTLD_NOW
	if l.handle != 0 {
		return ""
	}
	why := "it says nothing"
	if a, _, _ := syscall6X(dlerrorAddr, 0, 0, 0, 0, 0, 0); a != 0 {
		var b []byte
		for q := *(*unsafe.Pointer)(unsafe.Pointer(&a)); len(b) < 1000 && *(*byte)(q) != 0; q = unsafe.Add(q, 1) {
			b = append(b, *(*byte)(q))
		}
		why = string(b)
	}
	return "dlopen of " + framework + ": " + why
}

// name is a function's address, 0 when there is none: the framework's, else any library's that is loaded.
func (l *library) name(s string) uintptr {
	l.lock.Lock()
	defer l.lock.Unlock()
	a, ok := l.found[s]
	if !ok {
		a, _, _ = syscall6X(dlsymAddr, l.handle, l.cstr(s), 0, 0, 0, 0)
		if a == 0 {
			a, _, _ = syscall6X(dlsymAddr, ^uintptr(1), l.cstr(s), 0, 0, 0, 0) // RTLD_DEFAULT, -2
		}
		l.found[s] = a
	}
	return a
}

func (l *library) has(s string) bool { return l.name(s) != 0 }

func (l *library) call(s string, a ...uintptr) uint64 {
	var v [6]uintptr
	if len(a) > len(v) {
		panic("too many arguments for " + s)
	}
	copy(v[:], a)
	r, _, _ := syscall6X(l.name(s), v[0], v[1], v[2], v[3], v[4], v[5])
	return uint64(r)
}

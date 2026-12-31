package main

import (
	"os"

	"arbace/py"
)

// pythonAlone runs the one Python file (its absolute path) on the machine a program of several languages has, with Python's own library in
// the directory lib and the person's other modules beside the file. The machine reads no source itself: PYI_AOT_COMPILER, bin/arbace's
// script, does, for the file and each module the first time, and its answers are kept.
func pythonAlone(lib, path, name string, args []string) int {
	os.Setenv("PYI_AOT_MAIN", path)
	return py.AotMain("", "", append([]string{name}, args...), []string{"", lib})
}

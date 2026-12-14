// procs: child processes (RV9+): os/exec's clone(CLONE_VM|CLONE_VFORK) and execve of this program again, a pipe each way between
// parent and child, the children's exit statuses, a signal sent to a child, a child's environment, directory and inherited
// SIG_IGN. Run with "guard PATH": PATH executed, its error printed (check.bash's safety control: a path that is not this
// machine's executable is ENOEXEC, never run on the host).
package main

import (
	"bufio"
	"errors"
	"fmt"
	"io"
	"os"
	"os/exec"
	"os/signal"
	"path/filepath"
	"strings"
	"syscall"
)

func child(mode string) {
	switch mode {
	case "upper":
		b, _ := io.ReadAll(os.Stdin)
		fmt.Print(strings.ToUpper(string(b)))
	case "exit":
		fmt.Fprintln(os.Stderr, "child: exiting 7")
		os.Exit(7)
	case "wait":
		fmt.Println("ready")
		io.ReadAll(os.Stdin)
		fmt.Println("not reached")
	case "env":
		wd, _ := os.Getwd()
		fmt.Printf("PROBE_X=%s dir=%s\n", os.Getenv("PROBE_X"), wd[strings.LastIndex(wd, "/")+1:])
	case "ign":
		fmt.Printf("SIGHUP ignored: %v\n", signal.Ignored(syscall.SIGHUP))
	case "panic":
		panic("child's panic")
	}
	os.Exit(0)
}

func run(mode string) *exec.Cmd {
	self, _ := filepath.Abs(os.Args[0])
	c := exec.Command(self)
	c.Env = append(os.Environ(), "PROBE_CHILD="+mode)
	return c
}

func status(err error) string {
	var ee *exec.ExitError
	if errors.As(err, &ee) {
		ws := ee.Sys().(syscall.WaitStatus)
		if ws.Signaled() {
			return fmt.Sprintf("signaled %v", ws.Signal())
		}
		return fmt.Sprintf("exit %d", ws.ExitStatus())
	}
	if err != nil {
		return "error " + err.Error()
	}
	return "exit 0"
}

func main() {
	if m := os.Getenv("PROBE_CHILD"); m != "" {
		child(m)
	}
	if len(os.Args) > 2 && os.Args[1] == "guard" {
		c := exec.Command(os.Args[2])
		c.Env = append(os.Environ(), "PROBE_CHILD=exit")
		err := c.Run()
		fmt.Printf("guard: %v\n", err)
		return
	}

	// a pipe each way
	c := run("upper")
	c.Stdin = strings.NewReader("hello from the parent\n")
	out, err := c.Output()
	fmt.Printf("upper: %q %s\n", out, status(err))

	// exit statuses
	c = run("exit")
	var se strings.Builder
	c.Stderr = &se
	err = c.Run()
	fmt.Printf("exit: %s stderr %q\n", status(err), se.String())
	err = run("panic").Run()
	fmt.Printf("panic: %s\n", status(err))

	// a signal to a child blocked in a read
	c = run("wait")
	w, _ := c.StdinPipe()
	r, _ := c.StdoutPipe()
	if err := c.Start(); err != nil {
		fmt.Println("wait: start:", err)
		return
	}
	line, _ := bufio.NewReader(r).ReadString('\n')
	fmt.Printf("wait: child says %q\n", line)
	c.Process.Signal(syscall.SIGTERM)
	err = c.Wait()
	w.Close()
	fmt.Printf("wait: %s\n", status(err))

	// environment and directory
	os.Mkdir("procs.d", 0o755)
	c = run("env")
	c.Env = append(c.Env, "PROBE_X=42")
	c.Dir = "procs.d"
	out, err = c.Output()
	fmt.Printf("env: %q %s\n", out, status(err))

	// an inherited SIG_IGN (execve keeps it)
	signal.Ignore(syscall.SIGHUP)
	out, err = run("ign").Output()
	fmt.Printf("ign: %q %s\n", out, status(err))

	// a path that does not exist
	err = exec.Command("./no-such-program").Run()
	fmt.Printf("missing: %v\n", err)
}

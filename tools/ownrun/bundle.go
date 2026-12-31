package main

import (
	"archive/zip"
	"encoding/binary"
	"fmt"
	"io"
	"os"
	"strings"
)

// A built program (bin/arbace build) is this executable with the program after its last byte: a zip of the table and what the table names,
// then the zip's length in 8 bytes and bundleMark. Every input is opened by input, so a program that carries its own reads nothing else.

const bundleMark = "arbace: own files 1\n"

// carried is what this executable carries, by the names its table gives; nil when it is the runner alone.
var carried map[string][]byte

// input is the content of the input path: the executable's own when it carries a program, the file's when not.
func input(path string) ([]byte, error) {
	if carried == nil {
		return os.ReadFile(path)
	}
	if b, ok := carried[path]; ok {
		return b, nil
	}
	return nil, fmt.Errorf("the program was built without %s", path)
}

// openCarried reads the program this executable carries, if any.
func openCarried() error {
	name, err := os.Executable()
	if err != nil {
		return nil // no name of its own to open: the runner as bin/arbace starts it
	}
	f, err := os.Open(name)
	if err != nil {
		return nil
	}
	defer f.Close()
	st, err := f.Stat()
	if err != nil {
		return err
	}
	tail := make([]byte, 8+len(bundleMark))
	if _, err := f.ReadAt(tail, st.Size()-int64(len(tail))); err != nil || string(tail[8:]) != bundleMark {
		return nil
	}
	n := int64(binary.LittleEndian.Uint64(tail))
	at := st.Size() - int64(len(tail)) - n
	if n <= 0 || at < 0 {
		return fmt.Errorf("the program in %s is damaged", name)
	}
	z, err := zip.NewReader(io.NewSectionReader(f, at, n), n)
	if err != nil {
		return fmt.Errorf("the program in %s is damaged: %v", name, err)
	}
	carried = map[string][]byte{}
	for _, e := range z.File {
		r, err := e.Open()
		if err != nil {
			return fmt.Errorf("the program in %s is damaged: %v", name, err)
		}
		b, err := io.ReadAll(r)
		r.Close()
		if err != nil {
			return fmt.Errorf("the program in %s is damaged: %v", name, err)
		}
		carried[e.Name] = b
	}
	return nil
}

// build writes the program of the table path as the executable out: C's node program and Python's code go in; the other languages' libraries
// don't yet, and bin/arbace refuses them by name before it comes here.
func build(path, out string) (err error) {
	t, err := readTable(path)
	if err != nil {
		return err
	}
	text, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	table, inputs := string(text), [][2]string{}
	take := func(from, as string) {
		inputs = append(inputs, [2]string{from, as})
		table = strings.ReplaceAll(table, fmt.Sprintf("%q", from), fmt.Sprintf("%q", as))
	}
	for _, f := range t.order {
		switch f.lang {
		case "c":
		case "py":
			take(f.run, "python.ir")
		default:
			return fmt.Errorf("build takes no %s file yet", f.lang)
		}
	}
	if t.c != "" {
		take(t.c, "c.nodes")
	}
	self, err := os.Executable()
	if err != nil {
		return err
	}
	runner, err := os.Open(self)
	if err != nil {
		return err
	}
	defer runner.Close()
	// made beside out under another name, so that a build that ends early leaves no half program and an old one that runs is not written into
	tmp := fmt.Sprintf("%s.%d.new", out, os.Getpid())
	w, err := os.OpenFile(tmp, os.O_CREATE|os.O_EXCL|os.O_WRONLY, 0o755)
	if err != nil {
		return err
	}
	defer func() {
		if err != nil {
			w.Close()
			os.Remove(tmp)
		}
	}()
	if _, err = io.Copy(w, runner); err != nil {
		return err
	}
	at, err := w.Seek(0, io.SeekCurrent)
	if err != nil {
		return err
	}
	z := zip.NewWriter(w)
	add := func(name string, b []byte) error {
		e, err := z.Create(name)
		if err == nil {
			_, err = e.Write(b)
		}
		return err
	}
	if err = add("table.ae", []byte(table)); err != nil {
		return err
	}
	for _, i := range inputs {
		b, err := os.ReadFile(i[0])
		if err != nil {
			return err
		}
		if err := add(i[1], b); err != nil {
			return err
		}
	}
	if err = z.Close(); err != nil {
		return err
	}
	end, err := w.Seek(0, io.SeekCurrent)
	if err != nil {
		return err
	}
	if _, err = w.Write(append(binary.LittleEndian.AppendUint64(nil, uint64(end-at)), bundleMark...)); err != nil {
		return err
	}
	if err = w.Close(); err != nil {
		return err
	}
	return os.Rename(tmp, out)
}

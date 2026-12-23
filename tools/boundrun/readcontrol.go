package main

// boundrun read-control [--broken-reference] FILE... (unit-reader-1223, doc/core/SPEC.md §2.1): each FILE's text given to the
// five worlds this executable links, each by the entry its loads take (coreflat.LoadText, coremanaged.Load, corepy.Register,
// corehs.Register, corejs.Register), and held to coreread's own reading of it under the world's options, the reference: a text
// the reference refuses must be refused by the world with the reference's words, "WORLD: offset K: WHY", and one it reads not
// with such words. A line a world and text, then the counts; zero compared is a fault. --broken-reference: the reference's
// offset moved by one, the reference side's control (the harness rule 5, 2026-12-23): every refusal must then differ.

import (
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"strings"

	"arbace/ci"
	"arbace/coreflat"
	"arbace/corehs"
	"arbace/corejs"
	"arbace/coremanaged"
	"arbace/corepy"
	"arbace/coreread"
	"arbace/crt"
)

func readControl(args []string) int {
	broken := len(args) > 0 && args[0] == "--broken-reference"
	if broken {
		args = args[1:]
	}
	// corejs's entry lowers a JavaScript source before it reads the unit: an empty script's
	dir, err := os.MkdirTemp("", "read-control-*")
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	defer os.RemoveAll(dir)
	src := filepath.Join(dir, "empty.js")
	if err := os.WriteFile(src, []byte("0;\n"), 0o644); err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	// corejs's lines of what it left, kept out of the verdicts
	jsLog, err := os.Create(filepath.Join(dir, "corejs.log"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	defer jsLog.Close()
	// each world with the options it reads by: corepy's and corehs's maps of keyword keys and numbers beyond 64 bits as tokens
	pkw := coreread.Opts{KeywordKeys: true, Tokens: true, NoSets: true}
	worlds := []struct {
		name string
		opts coreread.Opts
		load func(path, text string) error
	}{
		{"coreflat", coreread.Opts{}, func(_, text string) error {
			_, err := coreflat.LoadText(ci.NewProg(crt.NewSys(crt.NewMem(), nil, os.Stdout, os.Stderr)), text)
			return err
		}},
		{"coremanaged", coreread.Opts{}, func(_, text string) error { _, err := coremanaged.Load(text); return err }},
		{"corepy", pkw, func(_, text string) error { return corepy.Register("", []byte(text), "read-control") }},
		{"corehs", pkw, func(_, text string) error { return corehs.Register("read-control:Main", []byte(text)) }},
		{"corejs", coreread.Opts{Ints: true}, func(path, _ string) error { return corejs.Register(src, "script", path, jsLog) }},
	}
	texts, compared, bad := 0, 0, 0
	for _, f := range args {
		b, err := os.ReadFile(f)
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return 70
		}
		texts++
		text := string(b)
		for _, w := range worlds {
			// the reference: coreread's own reading under the world's options
			want := ""
			if _, rerr := coreread.ReadWith("reference", w.opts, text); rerr != nil {
				var te *coreread.TextError
				if !errors.As(rerr, &te) {
					fmt.Fprintf(os.Stderr, "boundrun: the reference's refusal is no text's: %v\n", rerr)
					return 70
				}
				off := te.Off
				if broken {
					off++
				}
				want = fmt.Sprintf("offset %d: %s", off, te.Why)
			}
			got := "taken"
			if err := safeLoad(w.load, f, text); err != nil {
				got = strings.ReplaceAll(err.Error(), "\n", " ")
			}
			compared++
			var ok bool
			if want == "" {
				ok = !strings.Contains(got, w.name+": offset ")
			} else {
				ok = strings.Contains(got, w.name+": "+want)
			}
			verdict := "ok  "
			if !ok {
				verdict = "FAIL"
				bad++
			}
			ref := "the reference reads it"
			if want != "" {
				ref = "the reference's " + want
			}
			fmt.Printf("   %s %s %s: %s (%s)\n", verdict, filepath.Base(f), w.name, cut(got, 200), ref)
		}
	}
	fmt.Printf("read-control: %d texts, %d worlds' readings compared with the reference, %d differ\n", texts, compared, bad)
	if compared == 0 {
		fmt.Println("read-control: FAIL nothing compared")
		return 1
	}
	if bad > 0 {
		return 1
	}
	return 0
}

// safeLoad is a world's load, a panic its error
func safeLoad(load func(path, text string) error, path, text string) (err error) {
	defer func() {
		if r := recover(); r != nil {
			err = fmt.Errorf("panic: %v", r)
		}
	}()
	return load(path, text)
}

func cut(s string, n int) string {
	if len(s) > n {
		return s[:n] + "..."
	}
	return s
}

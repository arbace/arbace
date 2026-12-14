# Go's riscv64 decoder as Go forms

`cmd/vendor/golang_org/x/arch/riscv64/riscv64asm.ae` and `riscv64asm/` are golang.org/x/arch's `riscv64/riscv64asm`
(https://go.googlesource.com/arch, BSD 3-Clause, LICENSE.md) at `v0.27.1-0.20260521044007-9c1a596a2c97`: the copy TamaGo's
go1.27.1 tree (`/root/tamago-go`, pinned by `seed/goroot.sha256`) vendors at `src/cmd/vendor/golang.org/x/arch/riscv64/riscv64asm/`
(`arg.go`, `csr_string.go`, `decode.go`, `gnu.go`, `inst.go`, `plan9x.go`, `tables.go` generated from riscv-opcodes, `vector.go`;
7,040 lines), converted unchanged by repr/go's native reader, run in GOROOT/src/cmd:

    bin/repr-go read --goos linux --goarch amd64 --out OUT cmd/vendor/golang.org/x/arch/riscv64/riscv64asm

(`OUT/go/cmd/...` copied here). It is riscv64's second decoder (doc/asm/RISCV64-SURVEY.md, RVS8 (a), "As built: RV3 and RV4's Go
side"), built only into the light driver `rvgo` (`bin/repr-asm --arch riscv64 rvgo light`, with test/asm/rvgo-driver), in no
executable and no key (`bin/lib/version.bash`'s `arbace_crop_paths`).

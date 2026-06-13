# false-toto

A C11 GNU coreutils `false`-like command. `false-toto` exits immediately with
status `1`. With no extra arguments it produces no output. With extra non-meta
arguments it prints `false-toto: ignoring extra arguments` on stdout. Useful for
forcing script failure under `set -e`, stubbing commands that should fail, and
with `false || echo fallback` in shell conditionals.

## Build

```sh
make              # release binary: false-toto
make debug        # false-toto-debug (ASan/UBSan)
make test         # build and run tests/test_core
make clean        # remove build artefacts
make install      # install to /usr/local/bin (Linux/macOS; needs sudo)
```

**Linux:**

```sh
make clean && make
```

**Windows (MSYS2 UCRT64):**

Open the **MSYS2 UCRT64** terminal from the Start menu, then:

```sh
pacman -S make mingw-w64-ucrt-x86_64-gcc   # once
make clean && make && make test
```

Produces a native Windows executable (`false-toto` or `false-toto.exe`) that
runs in UCRT64, Git Bash, cmd, and PowerShell.

**Git Bash caveat:** ensure `/c/msys64/ucrt64/bin` is early on `PATH`
(before Anaconda). Otherwise `gcc --version` may work while `cc1` fails
silently. Prefer the UCRT64 shell, or:

```sh
PATH="/c/msys64/ucrt64/bin:$PATH" make
```

## Usage

| Invocation | Behaviour |
|---|---|
| `false-toto` | exits `1`; no output |
| `false-toto any args` | prints `false-toto: ignoring extra arguments`; exits `1` |
| `false-toto --help` / `false-toto --h` | prints usage on stdout; exits `1` |
| `false-toto --version` / `false-toto --v` | prints `false-toto <version>`; exits `1` |
| `false-toto --help --version` | `--help` wins; prints usage; exits `1` |
| `false-toto --version --help` | `--help` wins; prints usage; exits `1` |

Single-dash `-h` and `-v` are **not** special — they trigger the extra-args
notice like any other non-meta argument.

## Exit codes

| Code | Meaning |
|---|---|
| `1` | Normal exit, `--help`, `--version`, any arguments, or write failure; stderr format on write failure: `false-toto: <context>: <reason>` |

## Layout

```
false-toto/
├── LICENSE.txt
├── c_version.txt
├── Makefile
├── README.md
├── include/
│   ├── false_toto.h
│   ├── false_toto_emit.h
│   └── false_toto_cli.h
├── src/
│   ├── main.c
│   ├── false_toto_emit.c
│   └── false_toto_cli.c
└── tests/
    ├── test_runner.c
    └── test_scan_*.c / .h  →  tests/test_core
```

# Catnap

<p align="center">
  <img src="./img/catnap.png" alt="Catnap" width="225">
</p>

A lazy `cat` that can count. `catnap` prints a short preview of each file (the first 5 and last 5 lines by default, adjustable with `-s` and `-e`) followed by its character, word and line counts (like `wc`).

It's meant for a quick look at a file: what it is, how it starts and ends, and how big it is, without the whole file filling your terminal. Files that fit within the head and tail (10 lines or fewer by default) are shown in full. In longer files, the middle lines are collapsed into a single `... N lines hidden ...` marker. You can pass any number of files, and each one gets its own framed preview and counts. catnap is a single C file with no dependencies beyond the C standard library and POSIX `getopt`.

## Install

### Prebuilt binaries

Download the prebuilt binary for your platform (Linux, macOS, Windows) from the [releases page](https://github.com/SamuelZima/catnap/releases/latest), rename it to purely `catnap`, and put `catnap` somewhere on your `PATH`:

```sh
mv catnap-<OS>-<CPU> catnap
chmod +x catnap
sudo mv catnap /usr/local/bin/
```
> On macOS, if Gatekeeper blocks the binary, run `xattr -d com.apple.quarantine /usr/local/bin/catnap`.

### From source

Requires a C compiler (`gcc` or `clang`) and `make`.

```sh
git clone https://github.com/SamuelZima/catnap.git && cd catnap
make                            # builds ./catnap (make clean removes it)
sudo mv catnap /usr/local/bin/  # optional: put it on your PATH
```

## Usage

```
catnap [-hv] [-s n] [-e n] [file ...]
```

| Option | Description |
|--------|-------------|
| `-h`   | Show the help message |
| `-v`   | Show the version |
| `-s n` | Show the first `n` lines of each file (default: 5) |
| `-e n` | Show the last `n` lines of each file (default: 5) |

`catnap` takes one or more files as arguments. It does not read from standard input, so running it with no files prints nothing.

## Examples

### Single file

By default files with 10 lines or fewer are shown in full.
Longer files show the first 5 and last 5 lines, and the lines in between are hidden:

```
$ catnap nums.txt
──────── nums.txt ────────
   1 │ 1
   2 │ 2
   3 │ 3
   4 │ 4
   5 │ 5
     ⋮ ... 10 lines hidden ...
  16 │ 16
  17 │ 17
  18 │ 18
  19 │ 19
  20 │ 20
──────────────────────────
51 chars · 20 words · 20 lines
```

### Several files at once

Each file gets its own preview and counts. A file that can't be opened is reported, and catnap moves on to the next one:

```
$ catnap notes.txt missing.txt Makefile
──────── notes.txt ────────
   1 │ hello world
   2 │ second line
───────────────────────────
24 chars · 4 words · 2 lines
ERROR: Unable to open 'missing.txt' file.
──────── Makefile ────────
   1 │ all: catnap.c
   2 │ 	gcc catnap.c -o catnap
──────────────────────────
38 chars · 6 words · 2 lines
```

Shell globs work too: `catnap *.txt`.

### Custom head and tail

Use `-s` and `-e` to choose how many lines are shown from the start and end:

```
$ catnap -s 2 -e 3 nums.txt
──────── nums.txt ────────
   1 │ 1
   2 │ 2
     ⋮ ... 15 lines hidden ...
  18 │ 18
  19 │ 19
  20 │ 20
──────────────────────────
51 chars · 20 words · 20 lines
```

## Exit status

| Code | Meaning |
|------|---------|
| `0`  | Success |
| `1`  | At least one file could not be opened. The remaining files are still processed. |
| `2`  | Unknown option, or `-s`/`-e` given without a value |

## License

MIT. See [LICENSE](LICENSE).

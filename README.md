# Reverse Engineering Practice Ladder

Ten crackmes, each one teaching a different technique. Every level has been
verified solvable by a reference solver before shipping.

## The ladder

| Lvl | Name | Diff | What it teaches | Status |
|---|---|---|---|---|
| 01 | [The Doorman](level01/README.md) | ⭐ | plaintext strings; `strings(1)` | 🔓 open |
| 02 | [Whisper](level02/README.md) | ⭐ | XOR obfuscation defeats `strings` | 🔓 open |
| 03 | [The Accountant](level03/README.md) | ⭐⭐ | no stored key — constraints only | 🔓 open |
| 04 | [Registration](level04/README.md) | ⭐⭐ | keygen from a one-way hash | 🔓 open |
| 05 | [Rotor](level05/README.md) | ⭐⭐⭐ | stripped binaries; inverting transforms | 🔓 open |
| 06 | [Paranoid](level06/README.md) | ⭐⭐⭐ | anti-debug that fails *silently* | 🔓 open |
| 07 | [The Machine](level07/README.md) | ⭐⭐⭐⭐ | bytecode VM — logic as data | 🔓 open |
| 08 | [Feistel](level08/README.md) | ⭐⭐⭐⭐ | inverting a real block cipher | 🔓 open |
| 09 | [Phoenix](level09/README.md) | ⭐⭐⭐⭐⭐ | self-decrypting code in RWX memory | 🔓 open |
| 10 | [Hydra](level10/README.md) | ⭐⭐⭐⭐⭐ | all of the above + full keygen | 🔓 open |

Work them in order — several levels reuse a technique from an earlier one and
assume you have already met it. Levels 6 and 10 in particular will waste hours of
your life if you skip level 6's lesson.

## Important: the flag is keyed on the password

From level 02 onward the flag is **XOR-encrypted with the correct key**, so:

- `strings binary | grep flag` gets you nothing.
- Patching the comparison to always succeed prints the success banner and a line
  of **garbage** where the flag should be.

Patch freely — it is a legitimate and useful technique, and for understanding the
control flow it is often the fastest route. But the flag only appears when you
feed the program a genuinely correct key. Level 01 is exempt; it is a warm-up.

Levels 03, 04 and 10 accept many valid keys (or one per username), so their flags
use a fixed internal key instead — for those, the flag prints once any valid key
is accepted.

## Layout

```
levelNN/
  levelNN        the binary
  README.md      goal, rules, progressive hints, toolbox
.sources/        spoilers: C sources, generators, reference solvers — DO NOT READ
```

## Build characteristics

| Levels | Built with | Notes |
|---|---|---|
| 01–04, 06 | `-O0 -no-pie` | symbols intact, readable disassembly |
| 08, 09 | `-O1 -no-pie` | symbols intact |
| 05, 07, 10 | `-O1 -no-pie -s` | **stripped** |

`-no-pie` throughout, so addresses are static and easier to reason about. That is
a deliberate kindness; real targets are usually PIE.

To rebuild everything: `.sources/build.sh`

## House rules

1. No reading `.sources/`.
2. Work in order.
3. Report the key **and the method**. The method is the entire point — a flag
   with no story behind it teaches you nothing.
4. Use the hints when stuck, but exhaust your own ideas first. The last hint in
   each level is nearly a full solution, so spending it early wastes the level.

## Tooling

Already available: `gcc`, `objdump`, `radare2`, `strings`, `strace`, `python3`.

Worth installing:

```bash
sudo apt install gdb            # needed for the dynamic-analysis routes
pipx install pwntools           # scripting; handy from level 07 on
```

Optional but excellent: [Ghidra](https://ghidra-sre.org/) for a real decompiler,
or `pip install angr` if you want to try solving level 03 symbolically.

## Cheat sheet

```bash
strings -n 6 ./bin                       # literals
rabin2 -z ./bin                          # nicer string listing
objdump -d -M intel --no-show-raw-insn ./bin | less
objdump -s -j .rodata ./bin              # hex dump of read-only data
r2 -A ./bin                              # then: afl, s main, pdf, V
strace -f ./bin                          # syscalls
ltrace ./bin                             # library calls (apt install ltrace)
```

Finding `main` in a stripped binary:

```
r2 -A ./bin
[0x...]> afl              # look for main, or the fcn.* called by entry0
[0x...]> s entry0; pd 20  # main is the value loaded into rdi
```

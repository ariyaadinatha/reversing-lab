# Level 01 — "The Doorman"

**Difficulty:** ⭐ (1/10)
**Binary:** `./level01`
**Arch:** x86-64 ELF, dynamically linked, `-O0`, no PIE, not stripped

## Goal

The program asks for a password. Find it, feed it in, and get the flag.

## Rules

Two valid wins — try for both:

1. **Recover the password** and enter it legitimately.
2. **Patch the binary** so *any* input is accepted.

Do not read the source (there isn't one in this directory — it's kept elsewhere).

## Hints (peek only if stuck)

<details>
<summary>Hint 1</summary>

Before you disassemble anything, remember that compilers put string literals
right into the binary. There is a command whose entire job is finding them.
</details>

<details>
<summary>Hint 2</summary>

`strings -n 8 ./level01` — then filter out the libc/ELF noise.
</details>

<details>
<summary>Hint 3 — for the patching route</summary>

Find the comparison in `main`:

```
objdump -d -M intel --no-show-raw-insn ./level01 | sed -n '/<main>:/,/^$/p'
```

Look for the `call` to `strcmp`, then the `test`/`cmp` and the conditional
jump right after it. Flipping `jne` (`0x75`) to `je` (`0x74`) — or to a
two-byte nop — changes who gets in.
</details>

## Toolbox for this level

| Tool | Use |
|---|---|
| `strings` | pull literals out of `.rodata` |
| `objdump -d -M intel` | static disassembly |
| `rabin2 -z ./level01` | radare2's string lister (nicer output) |
| `r2 -d ./level01` | dynamic analysis, if you want the practice |
| `strace` | see the syscalls (overkill here, good habit) |

## Note

This is the only level whose flag sits in the binary as plaintext. From level 02
onward the flag is XOR-encrypted with the correct key, so `strings` and blind
patching stop being shortcuts. Enjoy the freebie.

## When you're done

Tell me the password, **how** you found it, and the flag — then move on to
[level 02](../level02/README.md).

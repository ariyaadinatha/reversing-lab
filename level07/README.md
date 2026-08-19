# Level 07 — "The Machine"

**Difficulty:** ⭐⭐⭐⭐ (8/10)
**Binary:** `./level07`
**Suggested tools:** r2, objdump, python3

## Goal

**Stripped.** You will reverse this binary completely, understand every instruction
in it, and still not know the password — because the password check is not in the code.
It is in a table of bytes that the code *interprets*.

Reverse the interpreter, then write a disassembler for its bytecode.

## Rules

- Recover the **real key**. Patching the comparison will get you the
  "accepted" banner, but the flag is XOR-keyed on the correct input, so a
  patched binary prints garbage. Patch for understanding; solve for the flag.
- No reading `../.sources/`.
- Report the key **and the method**.

## Hints

Open these one at a time, and only after you are genuinely stuck. Each one gives
away more than the last; the final hint in each level is close to a full solution.

<details>
<summary>Hint 1 — What am I looking at?</summary>

A dispatch loop: fetch a byte, switch on it, act, advance. That switch is the
instruction set of a tiny virtual machine. gcc usually compiles it to a
compare-and-branch chain at -O1, so read it as a series of `cmp`/`je` on the
opcode.
</details>

<details>
<summary>Hint 2 — Recover the ISA</summary>

There are 8 opcodes. Each instruction is exactly 2 bytes: opcode, then
operand. Work out what each one does to the single 8-bit accumulator, and
which ones can cause failure.
</details>

<details>
<summary>Hint 3 — The opcodes</summary>

0x01 load input[n] into acc, 0x02 xor, 0x03 add, 0x04 sub, 0x05 rotate left,
0x06 compare-or-fail, 0x07 length-check, 0xFF halt-success.
</details>

<details>
<summary>Hint 4 — Find the program</summary>

234 bytes in `.rodata`, starting `07 17 01 00 02 5c ...`. That first pair is
`LEN 0x17` — the password is 23 characters.
</details>

<details>
<summary>Hint 5 — Solving it</summary>

The program is 23 identical blocks: LOAD i, XOR k1, ADD k2, ROL r, CMP target.
For each block, start from `target` and undo the ops in reverse: rotate right,
subtract k2, xor k1. Script it — do not do this by hand 23 times.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

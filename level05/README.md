# Level 05 — "Rotor"

**Difficulty:** ⭐⭐⭐ (6/10)
**Binary:** `./level05`
**Suggested tools:** r2, objdump, python3

## Goal

**Stripped.** No symbol names, no `<main>` label to jump to. Recover the 18-character
key by running the transform backwards.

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
<summary>Hint 1 — Finding main without symbols</summary>

`_start` passes `main` to `__libc_start_main` — on x86-64 it is loaded into
`rdi` just before the call. In radare2: `aa; s entry0; pd 20`. Or let radare2
do it: `aaa` then `afl` and look for `main`/`fcn.` entries.
</details>

<details>
<summary>Hint 2 — The loop</summary>

One pass over your input, one byte at a time, comparing against an 18-byte
table. Three operations per byte, then the compare.
</details>

<details>
<summary>Hint 3 — The operations</summary>

An addition involving the loop counter, a XOR against a 5-byte repeating key,
and a bit rotation. Order matters — read the disassembly, do not guess.
</details>

<details>
<summary>Hint 4 — Rotation in disassembly</summary>

`rol al, 2` may appear as a shift/shift/or triple. Whatever form it takes, its
inverse is a rotate right by the same amount — not a shift right.
</details>

<details>
<summary>Hint 5 — Inversion recipe</summary>

For each i: `v = rotr8(tbl[i], 2); v ^= key[i%5]; key_char = (v - i*3) &
0xff`. Get the order backwards and you get mojibake.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

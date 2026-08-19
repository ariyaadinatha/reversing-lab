# Level 09 — "Phoenix"

**Difficulty:** ⭐⭐⭐⭐⭐ (10/10)
**Binary:** `./level09`
**Suggested tools:** objdump, r2, python3, gdb

## Goal

Disassemble this binary as carefully as you like. You will find code that reads
your input, allocates a page of memory, does something to a blob of data, and then
**calls into that memory**.

The function that actually checks your password does not exist in this file as code.
It exists as ciphertext.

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
<summary>Hint 1 — Confirm what is happening</summary>

Look for `mmap` with `PROT_WRITE`, a transform loop over a static byte array,
`mprotect` with `PROT_EXEC`, and then an indirect `call` through a register.
That is a runtime code loader.
</details>

<details>
<summary>Hint 2 — Two ways in</summary>

Static: the decryption keystream is right there in the loader, so decrypt the
blob yourself and disassemble the result. Dynamic: let the program decrypt it,
then dump the page after `mprotect` and before the call.
</details>

<details>
<summary>Hint 3 — The static route</summary>

`enc[i] = code[i] ^ ((0xA5 + i*17) & 0xff)`. Extract the 112-byte blob from
`.rodata`, XOR it, write it to a file, and disassemble raw: `objdump -D -b
binary -m i386:x86-64 -M intel payload.bin`
</details>

<details>
<summary>Hint 4 — Reading the payload</summary>

It takes two pointers: your input in `rdi`, and a 20-byte table in `rsi`. The
table is in plain `.rodata` — the *table* was never the secret, the transform
was.
</details>

<details>
<summary>Hint 5 — The transform</summary>

`tbl[i] == (s[i] ^ (0x37 + i*5)) + ((i*i) & 0x1f)`, all mod 256. Invert: `s[i]
= ((tbl[i] - (i*i & 0x1f)) & 0xff) ^ ((0x37 + i*5) & 0xff)`. 20 chars.
</details>

<details>
<summary>Hint 6 — If you prefer dynamic</summary>

Set a breakpoint on the indirect call, then in gdb: `dump binary memory p.bin
$rax $rax+112` (adjust the register to whichever one holds the pointer).
Disassemble that.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

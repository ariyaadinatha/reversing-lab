# Level 10 — "Hydra"

**Difficulty:** ⭐⭐⭐⭐⭐ (10/10)
**Binary:** `./level10`
**Suggested tools:** everything you have learned

## Goal

**Stripped. Three independent stages. Anti-debug. A bytecode VM. And a key that
depends on your username**, so nothing but a working keygen will do.

```
Username: >= 4 characters
Key:      AAAAAAAA-BBBBBBBB-CCCCCCCC   (uppercase hex, three 32-bit values)
```

Deliverable: a script that takes any username and prints a valid key. Prove it works
on `ariya` and on your own name.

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
<summary>Hint 1 — Get oriented first</summary>

Stripped, so find main via `entry0` as in level 5. Then map the three failure
branches — every one of them jumps to the same `[-] Invalid license` block.
Three checks, three stages.
</details>

<details>
<summary>Hint 2 — Stage 0: the username hash</summary>

One value `H` is computed from your username and feeds all three stages. It is
FNV-1a (init 0x811C9DC5, prime 0x01000193) followed by a MurmurHash-style
avalanche (xor-shift 13, multiply 0x5BD1E995, xor-shift 15).
</details>

<details>
<summary>Hint 3 — Stage 1 — and the trap</summary>

`A == H ^ 0x1337C0DE ^ taint`. Note that third term. It is the level 6 trick
again: `/proc/self/status` and `PTRACE_TRACEME`, XORing poison into the
comparison. Solve statically or neutralise the checks — but do not debug it
naively and trust what you see.
</details>

<details>
<summary>Hint 4 — Stage 2</summary>

A 4-round Feistel seeded with `L=A, R=H`, round keys 0xCAFEBABE, 0x8BADF00D,
0xFEEDFACE, 0xDEADC0DE, and `F(x,k) = ((x<<5) ^ (x>>3)) + (x^k)`. The result
is `L ^ R` of the final state. You run this **forwards** — no inversion
needed.
</details>

<details>
<summary>Hint 5 — Stage 3</summary>

The level 7 lesson at 32-bit width. A bytecode program with 5-byte
instructions (opcode + little-endian imm32): 0x11 xor, 0x12 add, 0x13 mul,
0x14 rotate-left, 0x15 `acc ^= acc >> imm`, 0x16 `acc ^= B`, 0xFF halt.
Accumulator starts at `A`. Transcribe the program and reimplement it.
</details>

<details>
<summary>Hint 6 — Assembling the keygen</summary>

All three stages are forward computations from the username. There is nothing
to invert anywhere in this level — the difficulty is entirely in reading the
machine correctly. Mask everything to 32 bits.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

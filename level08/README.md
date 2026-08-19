# Level 08 — "Feistel"

**Difficulty:** ⭐⭐⭐⭐ (8/10)
**Binary:** `./level08`
**Suggested tools:** objdump, r2, python3

## Goal

16 characters. The program encrypts your input with a real block cipher and compares
the result to embedded ciphertext. There is no per-character check to attack — get one byte
wrong and all 8 bytes of that block change.

You must recognise the construction and invert it.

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
<summary>Hint 1 — Recognise the shape</summary>

Two 32-bit halves, 8 rounds, and in each round one half is XORed with a
function of the other, then the halves swap. That is a Feistel network. Also:
0x9E3779B9 is the golden-ratio constant — if you see it, think TEA family.
</details>

<details>
<summary>Hint 2 — Why this is good news</summary>

A Feistel network is invertible *no matter what F does*. You do not need to
invert F. You do not even need to understand F. You only need to run the
rounds in reverse order.
</details>

<details>
<summary>Hint 3 — The inverse</summary>

Encryption round is `(L,R) -> (R, L ^ F(R,k))`. So decryption is `(L,R) -> (R
^ F(L,k), L)`, applied with the round keys in reverse order.
</details>

<details>
<summary>Hint 4 — Details that will bite you</summary>

F is `((x << 4) ^ (x >> 5)) + (x ^ k)` with 32-bit wraparound — mask with
0xFFFFFFFF after every operation in Python. The halves are loaded from the
buffer as **little-endian** u32.
</details>

<details>
<summary>Hint 5 — Answer shape</summary>

Decrypt both 8-byte blocks, concatenate, and you get 16 printable ASCII
characters. If you get garbage, check your endianness first and your round-key
order second.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

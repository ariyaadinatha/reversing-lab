# Level 04 — "Registration"

**Difficulty:** ⭐⭐ (4/10)
**Binary:** `./level04`
**Suggested tools:** objdump, r2, python3

## Goal

Username *and* serial. The valid serial is a function of the username you type,
so there is no single answer — you need a **keygen**.

Bonus objective: make it accept the username `ariya`.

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
<summary>Hint 1 — The shape of it</summary>

The program hashes your username, mangles the result, formats it as text, and
`strcmp`s that against your serial. Find the hash loop.
</details>

<details>
<summary>Hint 2 — Reading the hash</summary>

Three things to extract: the initial value of the accumulator, what happens to
it per character, and what happens to it once at the end.
</details>

<details>
<summary>Hint 3 — The multiply</summary>

`h*33` is usually compiled as `shl 5` + `add` — do not expect to see an `imul`
with 33 in it. The initial value is 0x1505; that constant is a well-known
fingerprint, search it.
</details>

<details>
<summary>Hint 4 — Output format</summary>

The final value is XORed with a famous constant and printed with `%08X`. Note
**uppercase** hex — get that wrong and a correct hash still fails.
</details>

<details>
<summary>Hint 5 — The point</summary>

You never inverted anything. A one-way hash is no obstacle to a keygen,
because you only ever need to run it forward.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

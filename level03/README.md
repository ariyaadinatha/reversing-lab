# Level 03 — "The Accountant"

**Difficulty:** ⭐⭐ (4/10)
**Binary:** `./level03`
**Suggested tools:** objdump, r2, python3, z3 (optional)

## Goal

Serial format `AAAA-BBBB-CCCC`. There is **no password stored in this binary
at all** — not encrypted, not encoded, not anywhere. Searching for it is a waste of
your time. The valid serials are defined by arithmetic rules, and there are many of
them.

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
<summary>Hint 1 — Nothing to find?</summary>

Correct. Stop searching and start reading. Find every conditional jump between
the input parsing and the success branch — each one is a rule you must
satisfy.
</details>

<details>
<summary>Hint 2 — Structure</summary>

There are three 4-digit groups, parsed into three integers. Then four checks:
one on the digits of the first group, and two that relate the later groups to
the earlier ones.
</details>

<details>
<summary>Hint 3 — The constants</summary>

Look for `17`, `7`, and `10000` (0x2710) as immediates. `imul`, `idiv`/magic-
number division, and modulo will be nearby.
</details>

<details>
<summary>Hint 4 — Full rules</summary>

digitsum(A) == 17; B == (A*7) % 10000; C == (A+B) % 10000. Now write a
generator and print a few valid serials.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

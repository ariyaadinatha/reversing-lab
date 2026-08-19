# Level 06 — "Paranoid"

**Difficulty:** ⭐⭐⭐ (6/10)
**Binary:** `./level06`
**Suggested tools:** objdump, r2, strace, ltrace, python3

## Goal

This binary does not want to be debugged, and it will **not tell you** when it
notices. There is no "debugger detected" message. It simply stops working — the correct
password gets rejected while you are attached.

Try it: solve it under a debugger and you will chase your own tail.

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
<summary>Hint 1 — Prove the trap exists</summary>

Run it normally, then under `strace`, and diff the behaviour with the *same*
input. If a password works in one and not the other, the program is watching.
</details>

<details>
<summary>Hint 2 — Three detections</summary>

Look for: a `fopen` of a path under `/proc`, a call to `ptrace`, and an
`rdtsc` instruction with a subtraction and a large comparison.
</details>

<details>
<summary>Hint 3 — What detection does</summary>

It does not exit. Each hit XORs a value into a single byte, and that byte is
added into the key schedule used to decode the expected password. Detected
means wrong key means silent failure.
</details>

<details>
<summary>Hint 4 — The fix</summary>

Two options: (a) analyse statically and never attach — the checks all evaluate
to zero when nobody is watching, so just read off the clean algorithm; (b)
patch all three detection functions to return 0, then debug freely.
</details>

<details>
<summary>Hint 5 — The algorithm</summary>

`expected[i] = enc[i] ^ ((0x77 + taint + i) & 0xff)`, and `taint == 0` on an
honest run. 18 characters.
</details>

<details>
<summary>Hint 6 — A note on `PTRACE_TRACEME`</summary>

The self-attach trick works because a process can only have one tracer. If it
succeeds, nobody had you — and the program politely detaches so you *can*
attach later. That is a courtesy, not a weakness.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

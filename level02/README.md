# Level 02 — "Whisper"

**Difficulty:** ⭐ (2/10)
**Binary:** `./level02`
**Suggested tools:** strings, rabin2 -z, objdump, r2

## Goal

A password prompt again — but this time `strings` will not hand it to you.
The secret is in the file. It is just not in a form you can read yet.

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
<summary>Hint 1 — Where did the string go?</summary>

It is still in `.rodata`, as a byte array. Look for a run of ~17 bytes that is
not obviously text. `objdump -s -j .rodata ./level02` dumps the section.
</details>

<details>
<summary>Hint 2 — How is it hidden?</summary>

The simplest possible obfuscation. Look at what `main` does to those bytes in
a loop *before* the comparison — one instruction is doing all the work.
</details>

<details>
<summary>Hint 3 — Just tell me the operation</summary>

It is a single-byte XOR. The key is an immediate operand in the decode loop.
Find it in the disassembly, then `python3 -c "print(''.join(chr(b^KEY) for b
in [...]))"`.
</details>

<details>
<summary>Hint 4 — The lazy route</summary>

You do not need to decrypt anything. The plaintext exists in memory right
before `strcmp`. Break there in a debugger and read the second argument.
</details>

## When you're done

Tell me the key, the method, and the flag — then say whether the difficulty jump
felt right. I will tune the next one.

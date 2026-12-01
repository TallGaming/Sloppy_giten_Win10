"""Dictionary banks (ms7f00-ms7f07) in a notation the translator can read and write (code-side
items 1 and 2 of the translation's requests).

A script calls a bank entry with opcodes 0x01-0x08 and a byte: CALL_BANK_SCRIPT_n runs entry E
of script file 0x7eff + n (scriptvm.c), found by its number (up to 256 per block, ScriptCode).
Banks 0-2 and 5-7 hold words. Bank 3 holds the battle messages' grammar: most entries test
whether the battle target or actor is a party member and print one of two texts:

    IF_OBJECT_IS_ALLY_NORMAL  1E 5C <jump> 00 04 <object>     (scriptactor.c OpIfObjectIsAlly)

<object> is 0xEB, the battle target (SCRIPT_REF_BATTLE_TARGET, -21), or 0xEC, the battle
actor (SCRIPT_REF_BATTLE_ACTOR, -20). It goes on when that object is a party member (party
members have negative ids) and jumps to <jump> otherwise; the party text ends with a JUMP over
the other one. 1E 5D (..._INVERTED) goes on when the object is not a party member. Bank 4 is a
library of script code.

The notation, beyond the script's ({n}, {dN:E}, {alt}..., {xHHHH}; giten_script.encode):

    {ally:target}A{else}B{/ally}   A when the battle target is a party member, else B
    {ally:actor}A{/ally}           A only when the actor is a party member
    {enemy:target}A{/enemy}        A only when the target is not a party member (1E 5D)
    {name:actor} {name:target}     the object's full name (PRINT_OPERAND_TEXT kind 0)
    {race:actor} {race:target}     its race, as an enemy is introduced (kind 2)
    {action} {skill}               the skill or item being used (kind 15), the skill's name (17)
    {op:HEX}                       any other opcode, its bytes as they are

Blocks nest. The END that closes every entry is left out and added back. An entry with other
jumps (bank 3 entries 4, 6 and 26 choose names by the party's health) is shown for reading but
is `bank-code`: the re-inserter keeps it as it is. render() of a `bank` entry assembles back to
the same bytes (checked by giten_insert.py --check).
"""
import json
import re
import struct
from pathlib import Path

import giten_script

HERE = Path(__file__).resolve().parent
OBJECTS = {0xEB: "target", 0xEC: "actor"}
REFS = {v: k for k, v in OBJECTS.items()}
IF_ALLY, IF_ENEMY, JUMP, END = 0x25C, 0x25D, 0x18, 0x00
PRINT_OPERAND_TEXT = 0x101
TOKEN_KINDS = {0: "name", 2: "race"}
KIND_TOKENS = {v: k for k, v in TOKEN_KINDS.items()}
# PRINT_OPERAND_TEXT with a fixed operand (TextToken.h; scriptactor.c ReadTextToken):
# kind 15, the skill or item being used; kind 17, the skill's name.
FIXED = {bytes.fromhex("1F010F0000"): "action", bytes.fromhex("1F01110000"): "skill"}
FIXED_BYTES = {v: k for k, v in FIXED.items()}
# Opcodes that giten_script.render spells out: the bank calls, the new line, inline text marks
RENDERED = set(range(1, 9)) | {0x0A} | {0x100 + (k & 0xFF) for k in giten_script.INLINE if k >= 0x100}


class BankError(Exception):
    pass


def _structure(code, tokens):
    """The entry as a tree: ("bytes", raw) for text and opcodes, ("if", op, object, then, else)
    for an ally test, or None when a jump does not fit the pattern."""
    starts = {t[1]: i for i, t in enumerate(tokens)}
    starts[tokens[-1][2] if tokens else 0] = len(tokens)  # the END after the body: a jump target

    def walk(i, stop):
        out = []
        while i < stop:
            t = tokens[i]
            if t[0] == "op" and t[3] in (IF_ALLY, IF_ENEMY):
                target = t[4][0][1]
                ref = code[t[2] - 1]
                if code[t[2] - 3:t[2] - 1] != b"\x00\x04" or ref not in OBJECTS or target not in starts:
                    return None
                j = starts[target]
                prev = tokens[j - 1]
                if prev[0] == "op" and prev[3] == JUMP and prev[4][0][1] > target and j - 1 > i:
                    end = prev[4][0][1]
                    if end not in starts:
                        return None
                    k = starts[end]
                    then, other = walk(i + 1, j - 1), walk(j, k)
                    i = k
                else:
                    then, other = walk(i + 1, j), []
                    i = j
                if then is None or other is None:
                    return None
                out.append(("if", t[3], OBJECTS[ref], then, other))
                continue
            if t[0] == "op" and t[4]:
                return None  # another jump: not in the notation
            out.append(("bytes", code[t[1]:t[2]], t))
            i += 1
        return out

    return walk(0, len(tokens))


def _render_tree(tree, word):
    out = []
    for node in tree:
        if node[0] == "if":
            _, op, obj, then, other = node
            tag = "ally" if op == IF_ALLY else "enemy"
            out.append("{%s:%s}%s" % (tag, obj, _render_tree(then, word)))
            if other:
                out.append("{else}%s" % _render_tree(other, word))
            out.append("{/%s}" % tag)
            continue
        raw, t = node[1], node[2]
        if t[0] == "text" or t[3] in RENDERED:
            out.append(giten_script.render(raw, word))
        elif (t[3] == PRINT_OPERAND_TEXT and len(raw) == 6 and raw[2] in TOKEN_KINDS
              and raw[3:5] == b"\x00\x04" and raw[5] in OBJECTS):
            out.append("{%s:%s}" % (TOKEN_KINDS[raw[2]], OBJECTS[raw[5]]))
        elif raw in FIXED:
            out.append("{%s}" % FIXED[raw])
        else:
            out.append("{op:%s}" % raw.hex().upper())
    return "".join(out)


def render(code, walker, word=None):
    """(kind, text): "bank" with the notation when it assembles back to the same bytes, else
    "bank-code" with a reading form ({op:HEX} for every opcode; not insertable)."""
    tokens = walker.walk(code)
    body = tokens[:-1] if tokens and tokens[-1][0] == "op" and tokens[-1][3] == END \
        and tokens[-1][1] == len(code) - 1 else None
    if body is not None:
        tree = _structure(code, body)
        if tree is not None:
            text = _render_tree(tree, word)
            try:
                if assemble(text) == code:
                    return "bank", text
            except (BankError, ValueError, UnicodeEncodeError):
                pass
    out = []
    for t in tokens:
        raw = code[t[1]:t[2]]
        out.append(giten_script.render(raw, word) if t[0] == "text" or t[3] in RENDERED
                   else "{op:%s}" % raw.hex().upper())
    return "bank-code", "".join(out)


TAG = re.compile(r"\{(ally|enemy|else|/ally|/enemy|name|race|action|skill|op)(?::([^{}]*))?\}")


def assemble(text):
    """The notation back to an entry's code, END included."""
    out = bytearray()
    stack = []  # [tag, position of the test's jump operand, position of the else JUMP's operand]
    pos = 0
    for m in TAG.finditer(text):
        out += giten_script.encode(text[pos:m.start()])
        pos = m.end()
        tag, arg = m.group(1), m.group(2)
        if tag in ("ally", "enemy"):
            if arg not in REFS:
                raise BankError("{%s:%s}: the object is actor or target" % (tag, arg))
            out += bytes([0x1E, 0x5C if tag == "ally" else 0x5D])
            stack.append([tag, len(out), None])
            out += b"\x00\x00\x00\x04" + bytes([REFS[arg]])
        elif tag == "else":
            if not stack or stack[-1][2] is not None:
                raise BankError("{else} outside a test, or twice")
            out += b"\x18"
            stack[-1][2] = len(out)
            out += b"\x00\x00"
            _aim(out, stack[-1][1], len(out))  # the test jumps to the other text
        elif tag in ("/ally", "/enemy"):
            if not stack or stack[-1][0] != tag[1:]:
                raise BankError("{%s} does not close the open test" % tag)
            name, test, other = stack.pop()
            _aim(out, other if other is not None else test, len(out))
        elif tag in ("name", "race"):
            if arg not in REFS:
                raise BankError("{%s:%s}: the object is actor or target" % (tag, arg))
            out += bytes([0x1F, 0x01, KIND_TOKENS[tag], 0x00, 0x04, REFS[arg]])
        elif tag in FIXED_BYTES:
            out += FIXED_BYTES[tag]
        else:  # op
            try:
                out += bytes.fromhex(arg or "")
            except ValueError:
                raise BankError("{op:%s} is not hex" % arg)
    out += giten_script.encode(text[pos:])
    if stack:
        raise BankError("{%s:...} is not closed" % stack[-1][0])
    return bytes(out) + b"\x00"


def _aim(out, operand, target):
    """A jump operand at `operand`: the u16 offset from the byte after it to `target`."""
    struct.pack_into("<H", out, operand, (target - (operand + 2)) & 0xFFFF)


READING = [
    (re.compile(r"\{ally:(\w+)\}"), r"[\1 in the party: "),
    (re.compile(r"\{enemy:(\w+)\}"), r"[\1 not in the party: "),
    (re.compile(r"\{else\}"), " | otherwise: "),
    (re.compile(r"\{/(ally|enemy)\}"), "]"),
    (re.compile(r"\{(name|race):(\w+)\}"), r"<\2 \1>"),
    (re.compile(r"\{(action|skill)\}"), r"<\1>"),
    (re.compile(r"\{op:[0-9A-F]*\}"), ""),
    (re.compile(r"\{n\}"), " "),
]


def reading(text):
    """A bank entry's notation as plain words for a dictionary call's =word in the script dump:
    no braces of its own, so a copied {dN:E=...} still ends at its first closing brace."""
    for pattern, repl in READING:
        text = pattern.sub(repl, text)
    return text.replace("{", "(").replace("}", ")")

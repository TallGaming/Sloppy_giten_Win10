"""Exact walker for the game's script code (D133), the base of the re-inserter.

A script entry is a stream of printable code page 932 characters (drawn) and opcodes (src/Script/
scriptctx.c IsScriptTextChar, scriptvm.c ExecScriptOpcode). Each opcode's operands follow it, in the
order its handler reads them; tools/text/opcodes.json gives that order as a grammar per opcode,
derived from the handlers in the decomp:

  b  1 byte      w  2 bytes     l  4 bytes     L  long-variable index (2 bytes)
  v  a value: kind byte, then the payload its kind reads (VALUE_PAYLOAD, ReadScriptOperand)
  o  an object reference: kind byte, then a value (ReadObjectRef)
  j  a jump: u16 offset from the byte after it (ReadJumpTarget)
  S  a switch table: (key, local, w) triples ending at key 0xFF; when local is nonzero the word
     is a jump (ReadScriptSwitch)

walk(code) splits an entry into tokens and fails loudly if anything does not fit: a walk that
runs past the end, or a jump that lands inside a token. An opcode missing from the table reads
nothing, as in the VM's default case, and is counted in Walker.unknown.
"""
import json
import struct
from pathlib import Path

HERE = Path(__file__).resolve().parent

# Payload of each value kind (ReadScriptOperand, src/Script/scriptactor.c). Kinds not listed
# read nothing more.
VALUE_PAYLOAD = {0: "b", 1: "w", 2: "l", 3: "b", 4: "b", 5: "w", 6: "v", 7: "v", 9: "w", 10: "o",
                 11: "w", 12: "o", 40: "b", 41: "b", 42: "w", 75: "v", 76: "v", 77: "v", 78: "v",
                 79: "v"}
VALUE_PAYLOAD.update({k: "w" for k in range(13, 25)})
VALUE_PAYLOAD.update({k: "o" for k in list(range(25, 40)) + list(range(43, 49)) + list(range(56, 75))
                      + list(range(80, 94))})


class WalkError(Exception):
    pass


def assemble(entries, choose=None):
    """The block's code as the game holds it (ReadScriptBlock, ResizeScriptEntry in
    src/Script/scriptvars.c): entries in order of their number, an entry that is absent kept as
    one 0 byte. A conditional entry is loaded only when its flag matches, and a later entry of
    the same number replaces an earlier one; `choose(number, candidates)` picks which candidate
    stands (default: the last, as if every flag matched). Returns (code, {number: (start, end,
    index into entries)})."""
    by_number = {}
    for k, (number, flag, code) in enumerate(entries):
        by_number.setdefault(number, []).append(k)
    out, spans = bytearray(), {}
    for number in range(256):
        candidates = by_number.get(number)
        if not candidates:
            out.append(0)
            continue
        k = choose(number, candidates) if choose else candidates[-1]
        code = entries[k][2] or b"\0"
        spans[number] = (len(out), len(out) + len(code), k)
        out += code
    return bytes(out), spans


def load_grammar(path=HERE / "opcodes.json"):
    """opcode number -> list of grammar tokens."""
    table = {}
    for row in json.loads(Path(path).read_text(encoding="utf-8")):
        table[row["value"]] = row["grammar"].split()
    return table


def is_text(code, i):
    """Length of the printable character at code[i], or 0 (IsScriptTextChar)."""
    c = code[i]
    if 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC:
        if i + 1 < len(code) and 0x40 <= code[i + 1] <= 0xFC and code[i + 1] != 0x7F:
            return 2
        return 0
    return 1 if (0x20 <= c <= 0x7E or 0xA1 <= c <= 0xDF) else 0


# Opcodes that may sit inside a line of text: a new line, dictionary calls (one operand byte),
# and the text-only extended opcodes (no operands). Kept in the translator's text as tokens.
INLINE = {0x0A: "{n}", 0x136: "{half-off}", 0x137: "{half-on}", 0x1D0: "{alt}", 0x1D1: "{/alt}",
          0x1D2: "{fast}", 0x1D3: "{/fast}", 0x1FA: "{delay-on}", 0x1FB: "{delay-off}",
          0x1B2: "{choice}"}
CALLS = range(0x01, 0x09)  # 0x01-0x08 e: dictionary entry e of ms7f00-ms7f07


def text_runs(code, tokens):
    """The lines of text of an assembled block: spans of consecutive text tokens and inline
    opcodes that hold at least one character or dictionary call (a call standing alone, such as
    a yes-or-no word or slow dots, is a line of its own: code-side item 5, D145). A jump target
    starts a new span, so no jump lands inside one. Returns [(start, end)]."""
    targets = {t for tok in tokens if tok[0] == "op" for _, t in tok[4]}
    spans, start, has_text = [], None, False
    for tok in tokens:
        inline = tok[0] == "text" or tok[3] in INLINE or tok[3] in CALLS
        if start is not None and (not inline or tok[1] in targets):
            if has_text:
                spans.append((start, tok[1]))
            start, has_text = None, False
        if inline:
            if start is None:
                start = tok[1]
            has_text = has_text or tok[0] == "text" or tok[3] in CALLS
    if start is not None and has_text:
        spans.append((start, tokens[-1][2]))
    return spans


def render(code, word=None):
    """A span's bytes as the translator reads them: characters, {n}, {dN:E=word}, {alt}..."""
    out, i = [], 0
    while i < len(code):
        n = is_text(code, i)
        if n:
            try:
                out.append(code[i:i + n].decode("cp932"))
            except UnicodeDecodeError:  # a code the game accepts but cp932 does not assign
                out.append("{x%s}" % code[i:i + n].hex().upper())
            i += n
        elif code[i] in CALLS:
            w = word((code[i] - 1, code[i + 1])) if word else None
            out.append("{d%d:%d%s}" % (code[i] - 1, code[i + 1], "=" + w if w else ""))
            i += 2
        elif code[i] == 0x0A:
            out.append("{n}")
            i += 1
        else:
            out.append(INLINE[0x100 + code[i + 1]])
            i += 2
    return "".join(out)


TOKEN_BYTES = {v: (bytes([k]) if k < 0x100 else bytes([0x1F, k & 0xFF])) for k, v in INLINE.items()}


def encode(text):
    """Translator text back to script bytes: {n}, {dN:E} or {dN:E=...}, {alt} and the other
    inline tokens become their opcodes; everything else is encoded in code page 932 (English
    letters are its half-width characters, drawn 8 pixels wide). Control bytes are refused."""
    out, i = bytearray(), 0
    while i < len(text):
        if text[i] == "{":
            end = text.index("}", i)
            token = text[i:end + 1]
            if token.startswith("{x"):
                out += bytes.fromhex(token[2:-1])
            elif token.startswith("{d") and ":" in token:
                bank, entry = token[2:-1].split("=")[0].split(":")
                out += bytes([int(bank) + 1, int(entry)])
            elif token in TOKEN_BYTES:
                out += TOKEN_BYTES[token]
            else:
                raise ValueError("unknown token %s" % token)
            i = end + 1
            continue
        raw = text[i].encode("cp932")
        if raw[0] < 0x20:
            raise ValueError("control character in text: %r" % text[i])
        out += raw
        i += 1
    return bytes(out)


class Walker:
    def __init__(self, grammar):
        self.grammar = grammar
        self.unknown = {}  # opcode -> times met; the VM ignores them (default case)

    def need(self, code, pos, n):
        if pos + n > len(code):
            raise WalkError("operand runs past the end at %d" % pos)

    def operand(self, code, pos, token, jumps):
        """Reads one grammar token at pos; returns the position after it. Jump operands are
        appended to jumps as (operand position, target)."""
        if token in ("b", "w", "l", "L"):
            n = {"b": 1, "w": 2, "l": 4, "L": 2}[token]
            self.need(code, pos, n)
            return pos + n
        if token == "j":
            self.need(code, pos, 2)
            target = (pos + 2 + struct.unpack_from("<H", code, pos)[0]) & 0xFFFF
            jumps.append((pos, target))
            return pos + 2
        if token == "v":
            self.need(code, pos, 1)
            payload = VALUE_PAYLOAD.get(code[pos])
            return self.operand(code, pos + 1, payload, jumps) if payload else pos + 1
        if token == "o":
            self.need(code, pos, 1)
            return self.operand(code, pos + 1, "v", jumps)
        if token == "P":  # PRINT_OPERAND_TEXT: b k, then by k (OpPrintOperandText)
            self.need(code, pos, 1)
            k = code[pos]
            rest = "o" if k in (0, 16, 18) else "b v" if k in (1, 2, 3, 7, 8, 9, 10, 11) else \
                "v" if k in (4, 5, 6, 12, 13, 14, 15, 17, 19) else ""
            pos += 1
            for t in rest.split():
                pos = self.operand(code, pos, t, jumps)
            return pos
        if token == "F":  # IF_ANY/ALL_FLAGS: b b pairs, the last one starting with 0xFF
            while True:
                self.need(code, pos, 2)
                pos += 2
                if code[pos - 2] == 0xFF:
                    return pos
        if token == "I":  # IF_HAS_ALL_ITEMS: values until one is -1 as an i16
            while True:
                kind = code[pos] if pos < len(code) else None
                end = self.operand(code, pos, "v", jumps)
                raw = code[pos + 1:end]
                if kind in (1, 5) + tuple(range(13, 25)) and raw == b"\xff\xff":
                    return end
                if kind == 4 and raw == b"\xff":
                    return end
                if kind == 2 and raw[:2] == b"\xff\xff":
                    return end
                pos = end
        if token == "W":  # WAIT_MESSAGE: b b kind, one more b when kind is 0 or 2
            self.need(code, pos, 2)
            return pos + 2 + (1 if code[pos + 1] in (0, 2) else 0)
        if token == "Z":  # QUEUE_AUTO_MOVES: bytes up to and including 0xFF
            end = code.find(b"\xff", pos)
            if end < 0:
                raise WalkError("move list without its 0xFF end at %d" % pos)
            return end + 1
        if token == "M":  # ENTER_FIELD_MAP: b q, then L if q else six values
            self.need(code, pos, 1)
            q = code[pos]
            pos += 1
            for t in (["L"] if q else ["v"] * 6):
                pos = self.operand(code, pos, t, jumps)
            return pos
        if token == "S":
            while True:
                self.need(code, pos, 1)
                key = code[pos]
                pos += 1
                if key == 0xFF:
                    return pos
                self.need(code, pos, 3)
                if code[pos]:
                    self.operand(code, pos + 1, "j", jumps)
                pos += 3
        raise WalkError("unknown grammar token %r" % token)

    def walk(self, code):
        """Tokens of one entry: ("text", start, end) and ("op", start, end, opcode, jumps)."""
        tokens, pos = [], 0
        while pos < len(code):
            n = is_text(code, pos)
            if n:
                tokens.append(("text", pos, pos + n))
                pos += n
                continue
            start, op = pos, code[pos]
            pos += 1
            if op in (0x1D, 0x1E, 0x1F):
                self.need(code, pos, 1)
                op = {0x1F: 0x100, 0x1E: 0x200, 0x1D: 0x300}[op] + code[pos]
                pos += 1
            elif 0x81 <= op <= 0x9F or 0xE0 <= op <= 0xFC:
                # ReadCodeChar takes the next byte with a lead byte whatever it is; with a
                # trail byte that is not printable the pair is an opcode the VM ignores.
                self.need(code, pos, 1)
                op = (op << 8) | code[pos]
                pos += 1
            grammar = self.grammar.get(op)
            if grammar is None:
                # The VM's default case: an opcode it does not know reads nothing more.
                self.unknown[op] = self.unknown.get(op, 0) + 1
                grammar = ()
            jumps = []
            for token in grammar:
                pos = self.operand(code, pos, token, jumps)
            tokens.append(("op", start, pos, op, jumps))
        if pos != len(code):
            raise WalkError("walk ended at %d, entry is %d bytes" % (pos, len(code)))
        starts = {t[1] for t in tokens} | {len(code)}
        for t in tokens:
            if t[0] == "op":
                for at, target in t[4]:
                    if target not in starts:
                        raise WalkError("jump at %d lands at %d, inside a token" % (at, target))
        return tokens


def encode_block(entries):
    """One script block as on the disc: u16 size, then the XOR stream of u16 count and the
    entries (number, length or 0xFFFF + flag bank + flag index + length, code). The inverse of
    giten_text.script_blocks for one block."""
    body = bytearray(struct.pack("<H", len(entries)))
    for number, flag, code in entries:
        body.append(number)
        if flag:
            body += b"\xff\xff" + bytes(flag)
        body += struct.pack("<H", len(code)) + code
    key = ((len(body) >> 8) ^ len(body)) & 0xFF
    out = bytearray(struct.pack("<H", len(body)))
    for plain in body:
        key = plain ^ key
        out.append(key)
    return bytes(out)


class Block:
    """One script block, walked as the game assembles it, for finding and replacing its text.
    A block whose entries share a number (conditional variants) is walked once per variant."""

    def __init__(self, walker, entries):
        self.walker, self.entries = walker, entries
        self.views = {}
        count = {}
        for number, flag, code in entries:
            count[number] = count.get(number, 0) + 1
        self.shared = {n for n, c in count.items() if c > 1}

    def view(self, k):
        """(start of entry k in the assembled code, its tokens, its text spans), positions
        relative to the entry start; spans are clipped to the entry."""
        number = self.entries[k][0]
        key = k if number in self.shared else None
        if key not in self.views:
            code, spans = assemble(self.entries, (lambda n, c: k if n == number else c[-1]) if key is not None else None)
            tokens = self.walker.walk(code)
            self.views[key] = (spans, tokens, text_runs(code, tokens))
        spans, tokens, runs = self.views[key]
        a, z, _ = spans[number]
        mine = [t for t in tokens if a <= t[1] < z]
        return a, mine, [(max(s, a) - a, min(e, z) - a) for s, e in runs if s < z and e > a]

    def patch(self, k, replace):
        """Entry k's code with some text spans replaced: replace maps a span's start (in the
        entry) to its new bytes. Every jump inside the entry is re-aimed. Raises WalkError for a
        start that is not a text span, or a jump that leaves the entry while lengths change."""
        a, tokens, runs = self.view(k)
        code = self.entries[k][2]
        ends = dict(runs)
        if any(s not in ends for s in replace):
            raise WalkError("not a text span: %s" % sorted(set(replace) - set(ends)))
        edits = sorted((s, ends[s], new) for s, new in replace.items())

        def moved(p):
            return p + sum(len(new) - (e - s) for s, e, new in edits if e <= p)

        out, last = bytearray(), 0
        for s, e, new in edits:
            out += code[last:s] + new
            last = e
        out += code[last:]
        delta = len(out) - len(code)
        for tok in tokens:
            if tok[0] != "op":
                continue
            for at, target in tok[4]:
                at, target = at - a, target - a
                if not (0 <= target <= len(code)):
                    if delta:
                        raise WalkError("jump at %d leaves the entry" % at)
                    continue
                struct.pack_into("<H", out, moved(at), (moved(target) - moved(at + 2)) & 0xFFFF)
        return bytes(out)

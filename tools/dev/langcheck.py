#!/usr/bin/env python3
"""Which of Willows' texts have no Russian translation in src/lang_ru.inc, and which translations are wrong?

  tools/dev/langcheck.py          lists what is missing or wrong; exit status 1 when there is something
  tools/dev/langcheck.py --all    lists every text that was found, with its place

A text is found when it is written inside tr("...") or T("..."), or given to one of the helpers in HELPERS, which translate what they
get. Texts that reach tr() through a table are marked in the source: a comment  lang: NAME  on the line before the table's first line
and  lang: end  after it. Checked as well: the %d, %s ... of a translation are those of the English text, in the same order; no text
is there twice, and none is left over. (The installer and the Terminal are in English only.)"""
import re, sys, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]
FILES = [p for p in sorted((ROOT / "src").glob("*")) if p.suffix in (".c", ".inc", ".cpp") and p.name != "lang_ru.inc"]
APPS = [ROOT / "apps" / n for n in ("files.c", "settings.c", "notes.c", "update.h")]
HELPERS = {"files.c": "cmd_button menu_add", "settings.c": "head para row toggle switch_row swatches slider choice button info N", "src": "tray_note text_tr shutdown_screen fail_tr"}
STR = r'"(?:[^"\\]|\\.)*"'

def unquote(s): return s[1:-1].encode("utf-8").decode("unicode_escape").encode("latin-1").decode("utf-8")

def strings_in_call(text, at):
    """the string literals of the call whose opening bracket is at `at` (not those of calls inside it)"""
    depth, i, out = 0, at, []
    while i < len(text):
        c = text[i]
        if c == '"':
            m = re.compile(STR).match(text, i); out.append((depth, i, m.group(0))); i = m.end(); continue
        if c == "'": i += 4 if text[i + 1] == "\\" else 3; continue
        if c in "([{": depth += 1
        elif c in ")]}":
            depth -= 1
            if not depth: break
        i += 1
    return [(p, s) for d, p, s in out if d == 1 or text[at - 1] == "N"]

def found():
    for p in FILES + [a for a in APPS if a.exists()]:
        text = re.sub(r"/\*(?!\s*lang:).*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), p.read_text("utf-8"), flags=re.S)
        app = p.parent.name == "apps"
        names = ["T"] if app else ["tr"]
        names += HELPERS.get(p.name if app else "src", "").split()
        for m in re.finditer(r"(?<![\w#])(?:%s)\(" % "|".join(names), text):
            if text.rfind("#define", text.rfind("\n", 0, m.start()) + 1, m.start()) >= 0 or re.search(r"(void|int|char \*)\s*$", text[:m.start()]): continue
            for at, s in strings_in_call(text, m.end() - 1): yield p, text.count("\n", 0, at) + 1, unquote(s)
        for m in re.finditer(r"/\*\s*lang: (?!end)[^*]*\*/(.*?)/\*\s*lang: end\s*\*/", text, flags=re.S):
            for s in re.finditer(STR, m.group(1)): yield p, text.count("\n", 0, m.start(1) + s.start()) + 1, unquote(s.group(0))

def skip(s):        # nothing to translate: no letters, or a name, a size, a file
    t = re.sub(r"%[-0-9.]*(?:ll|l)?[a-zA-Z%]", "", s)
    return not re.search(r"[A-Za-z]{2}|\b[a-z]\b", t) or re.fullmatch(r"[\d x]+", t) or s in KEEP or re.match(r"\.\w+$|C:\\|([a-z0-9]{1,5} )+[a-z0-9]{1,5}$|pdf$", s)
KEEP = {"", "-", "Wi-Fi", "Русский", "English", "Windows", "WWP1"}

def main():
    ru, bad = {}, 0
    for a, b in re.findall(r"\{(%s),\s*(%s)\}" % (STR, STR), (ROOT / "src/lang_ru.inc").read_text("utf-8")):
        a, b = unquote(a), unquote(b)
        if a in ru: print("twice:", repr(a)); bad = 1
        ru[a] = b; spec = lambda s: re.findall(r"%[-0-9.]*(?:ll|l)?[a-zA-Z%]", s)
        if spec(a) != spec(b): print("other %% codes: %r  ->  %r" % (a, b)); bad = 1
    seen, used = set(), set()
    for p, line, s in found():
        used.add(s)
        if "--all" in sys.argv: print("%s:%d: %r" % (p.relative_to(ROOT), line, s))
        if s in ru or s in seen or skip(s): continue
        seen.add(s); bad = 1; print("%s:%d: no translation: %r" % (p.relative_to(ROOT), line, s))
    loose = (ROOT / "src/lang_ru.inc").read_text("utf-8").partition("found by name")[2]        # programs' names, Wi-Fi errors: behind that comment
    for a, _ in re.findall(r"\{(%s),\s*(%s)\}" % (STR, STR), loose): used.add(unquote(a))
    for s in ru:
        if s not in used: bad = 1; print("never used: %r" % s)
    print("%d texts, %d translated, %d missing" % (len({s for s in used if not skip(s)}), len(ru), len(seen)))
    return bad

sys.exit(main())

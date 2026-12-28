"""The page of the .inc files, read from include/asmatic-asm: every constant (equ, %define, enum) and macro with its comment.
Only the files tracked by git: a file still being written is not documented. search_entries() adds every name to the search."""

import re

FILES = {  # shown first, then the others by name: file -> (what it holds in English, in French)
    "exception/define.inc": ("Return codes of the library.", "Codes de retour de la bibliothèque."),
    "exception/fatal.inc": ("Exit codes of [`fatal` and `panic`](page:exception).", "Codes de sortie de [`fatal` et `panic`](page:exception)."),
    "system/args.inc": ("The stack at the start of the program, the auxiliary vector and the limits of the arguments.", "La pile au démarrage du programme, le vecteur auxiliaire et les limites des arguments."),
    "system/call.inc": ("System call numbers (Linux x86-64), given in `rax`.", "Numéros d'appels système (Linux x86-64), donnés dans `rax`."),
    "system/canary.inc": ("The [stack canary](page:tls#canary) in a NASM function.", "Le [canari de pile](page:tls#canary) dans une fonction NASM."),
    "system/define.inc": ("Sizes, stack alignment, standard file descriptors.", "Tailles, alignement de la pile, descripteurs de fichiers standards."),
    "system/elf.inc": ("Layout of an ELF file (names of `elf.h`): headers, dynamic section, relocations.", "Organisation d'un fichier ELF (noms de `elf.h`) : en-têtes, section dynamique, relocations."),
    "system/limits.inc": ("Limits of the system (names of `limits.h`).", "Limites du système (noms de `limits.h`)."),
    "system/tls.inc": ("What `_start` uses to build the [TLS block](page:tls).", "Ce que `_start` utilise pour construire le [bloc TLS](page:tls)."),
    "utils/ascii.inc": ("End of file and control characters.", "Fin de fichier et caractères de contrôle."),
    "utils/constant.inc": ("Mathematical constants.", "Constantes mathématiques."),
    "utils/define.inc": ("Sizes of the types, masks, `NULL`, booleans.", "Tailles des types, masques, `NULL`, booléens."),
    "utils/enum.inc": ("Named constants with an automatic value.", "Constantes nommées à valeur automatique."),
    "utils/limits.inc": ("Limits of the integer types (names of `stdint.h`).", "Limites des types entiers (noms de `stdint.h`)."),
    "utils/macro.inc": ("Alignment of the stack before a `call`.", "Alignement de la pile avant un `call`."),
}
TEXT = {
    "en": {"title": "Include files", "summary": "Every constant and macro of the .inc files, read from the sources.", "name": "Name", "value": "Value", "about": "Meaning", "macro": "macro",
           "lead": "Give both folders to NASM: `-I <prefix>/include -I <prefix>/include/asmatic-asm` (CMake does it), then include a file by its full name, for example `%include \"asmatic-asm/system/call.inc\"`.\n\nThe meanings are the comments of the sources."},
    "fr": {"title": "Fichiers d'inclusion", "summary": "Chaque constante et macro des fichiers .inc, lue dans les sources.", "name": "Nom", "value": "Valeur", "about": "Sens", "macro": "macro",
           "lead": "Donner les deux dossiers à NASM : `-I <préfixe>/include -I <préfixe>/include/asmatic-asm` (CMake le fait), puis inclure un fichier par son nom complet, par exemple `%include \"asmatic-asm/system/call.inc\"`.\n\n> [!NOTE]\n> Les sens sont les commentaires des sources, écrits en anglais."},
}

def parse(text: str) -> list[tuple[str, str, str]]:
    """(name, value ("" for a macro), comment) of each public name of a .inc file, in order."""
    out, counter, above, depth = [], 0, "", 0
    for line in text.split("\n"):
        code, _, comment = (part.strip() for part in line.partition(";"))
        if code.startswith("%endmacro"):
            depth = 0
        elif m := re.match(r"%macro\s+(\w+)\s+(\S+)", code):
            out.append((m.group(1), "", above))
            depth = 1
        elif depth:
            continue
        elif m := re.match(r"%define\s+(\w+)\s+(\S.*)", code) or re.match(r"(\w+)\s+equ\s+(.+)", code):
            out.append((m.group(1), m.group(2), comment))
        elif m := re.match(r"enum\s+\w+\s*,\s*(\w+)(?:\s*,\s*(\d+))?", code):
            counter = int(m.group(2)) if m.group(2) else counter
            out.append((m.group(1), str(counter), comment))
            counter += 1
        above = comment if not code else ""
    return out

def files(ctx: object) -> list[tuple[str, list]]:
    root = (ctx.site / ".." / "..").resolve()
    tracked = ctx.git("-C", str(root), "ls-files", "include/asmatic-asm").split()
    names = sorted(path.removeprefix("include/asmatic-asm/") for path in tracked if path.endswith(".inc"))
    missing = [name for name in names if name not in FILES]
    if missing:
        raise SystemExit("includes.py: describe %s in FILES" % ", ".join(missing))
    return [(name, parse((root / "include" / "asmatic-asm" / name).read_text(encoding="utf-8"))) for name in names]

def anchor(name: str) -> str:
    return name.removesuffix(".inc").replace("/", "-")

def pages(ctx: object) -> list[dict]:
    page = {"slug": "includes", "section": "reference", "order": 50, "kind": ""}
    for lang in ctx.langs:
        t, md = TEXT[lang], []
        for name, rows in files(ctx):
            md.append("## `%s` {#%s}\n\n%s\n" % (name, anchor(name), FILES[name][lang == "fr"]))
            md.append("| %s | %s | %s |\n|---|---|---|" % (t["name"], t["value"], t["about"]))
            md += ["| `%s` | %s | %s |" % (key, "`%s`" % value if value else t["macro"], comment.replace("|", "\\|")) for key, value, comment in rows]
            md.append("")
        page[lang] = {"title": t["title"], "summary": t["summary"], "keywords": "inc include constants macros nasm equ define constantes", "md": t["lead"] + "\n\n" + "\n".join(md)}
    return [page]

def search_entries(ctx: object) -> list[dict]:
    return [{"k": "constant" if value else "macro", "l": lang, "t": key, "d": "%s%s" % (value + " - " if value else "", comment), "u": "includes.html#" + anchor(name), "x": name}
            for lang in ctx.langs for name, rows in files(ctx) for key, value, comment in rows]

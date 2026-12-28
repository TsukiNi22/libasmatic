"""No page: adds every function and global of the C headers to the search, each one opens its place in the reference."""

import re

HEADERS = {"start.h": "start", "string/len.h": "string", "array/len.h": "array", "array/call.h": "array", "array/call2.h": "array", "exception/fatal.h": "exception"}
ANCHORS = {"atexit": "atexit", "stack_smashed": "canary", "__stack_chk_fail": "canary", "strlen": "strlen", "arraylen": "arraylen", "call_array2_": "arguments", "call_rarray2_": "arguments"}
DEFAULT = {"start": "exit", "array": "call", "exception": "functions"}  # section of the functions that are not in ANCHORS

def pages(ctx: object) -> list[dict]:
    return []

def search_entries(ctx: object) -> list[dict]:
    out = []
    for header, slug in HEADERS.items():
        text = (ctx.site / ".." / ".." / "include" / "asmatic" / header).resolve().read_text(encoding="utf-8")
        names = [(name, "function", ANCHORS.get(name) or DEFAULT[slug]) for name in re.findall(r"^(?:void|int|int64_t|size_t) (\w+)\(", text, re.M)]
        names += [(name, "global", "globals") for name in re.findall(r"^extern .*?(\w+);", text, re.M)]
        out += [{"k": kind, "l": lang, "t": name, "d": "asmatic/" + header, "u": "%s.html#%s" % (slug, anchor), "x": ""} for name, kind, anchor in names for lang in ctx.langs]
    return out

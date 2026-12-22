"""Independent Python implementation of the historical R lookup rules."""
import csv
import io
from pathlib import Path
import re
import subprocess
import sys

cli, root = sys.argv[1], Path(sys.argv[2])
files = sorted(root.glob("*.csv"))
def rows(i):
    with files[i].open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))
lex, sem, fun, _, variants = [rows(i) for i in range(5)]
fold = str.maketrans("áéíóúüñ", "aeiouun")
separators = re.compile(r"""[\s¿?¡!;:,.()\[\]{}"'\-_/]+""")
def norm(s):
    return separators.sub(" ", s.lower().translate(fold)).strip()
byid = {r["id_palabra"]: r for r in lex}
semid = {r["id_palabra"]: r for r in sem}
funid = {r["id_palabra"]: r for r in fun}
word, lemma, variant = {}, {}, {}
for r in lex:
    word.setdefault(norm(r["palabra"]), []).append(r)
    lemma.setdefault(norm(r["lema"]), []).append(r)
for r in variants:
    variant.setdefault(norm(r["forma"]), []).append(r)
def resolve(t):
    if t in word:
        a = word[t]
        return a[0], "directo", "coincidencia_palabra_lexico", len(a)
    if t in lemma:
        a = lemma[t]
        return a[0], "directo", "coincidencia_lema_lexico", len(a)
    if t in variant:
        a = variant[t]
        return byid[a[0]["id_palabra"]], "variante", a[0]["regla"], len(a)
    candidates = []
    for suffix, replacement, minimum in [
        ("ces","z",0),("es","",3),("s","",2),("as","o",3),
        ("as","a",3),("os","o",3),("a","o",2)]:
        if len(t)>minimum and t.endswith(suffix):
            v = t[:-len(suffix)] + replacement
            if v and v not in candidates:
                candidates.append(v)
    for c in candidates:
        a = [r for r in lex if norm(r["palabra"]) == c or norm(r["lema"]) == c]
        if a:
            return a[0], "regla_flexion", "plural_genero_prudente", len(a)
    return None, "no_registrado", "sin_coincidencia", 0

texts = ([r["palabra"] for r in lex] + [r["lema"] for r in lex] +
         [r["forma"] for r in variants] +
         ["¿La evidencia confirma la mejora del proceso?", "¡Niño, acción y memoria!",
          "zxqdesconocido", "xyzces xyzadas xyzos xyzs", "", "  ¿?  "] +
         [r["palabra"] + "s" for r in lex[:200]])
p = subprocess.run([cli, str(root), "legacy", "--batch"],
                   input="\n".join(texts)+"\n", text=True, encoding="utf-8",
                   capture_output=True, check=True)
actual = list(csv.DictReader(io.StringIO(p.stdout)))
expected = [(i, j, token) for i, text in enumerate(texts,1)
            for j, token in enumerate(norm(text).split(),1)]
assert len(actual) == len(expected), (len(actual), len(expected))
for row, (i, j, token) in zip(actual, expected):
    r, method, rule, n = resolve(token)
    ident = r["id_palabra"] if r else ""
    evidence = bool(r and r["peso_semantico"] in ("alto","medio")
                    and r["procesar_como_stopword"] != "si")
    assert (int(row["text_index"]),int(row["position"]),row["token"],row["id"],
            row["lemma"],row["method"],row["rule"],int(row["candidates"]),
            int(row["registered"]),int(row["evidence"])) == (
            i,j,token,ident,r["lema"] if r else "",method,rule,n,
            int(r is not None),int(evidence)), (row, r, method, rule)
    if r:
        assert row["category"] == r["categoria_gramatical"]
        assert row["semantic_type"] == semid[ident]["tipo_semantico"]
        assert row["role"] == funid[ident]["rol_funcional"]
    original = texts[i-1].encode("utf-8")[int(row["start"]):int(row["end"])].decode("utf-8")
    assert norm(original) == token
print("LSS-H04 Python–C historical reference PASS:", len(actual), "tokens")

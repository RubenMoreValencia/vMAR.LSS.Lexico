# vMAR.LSS.Lexico

[Español](README.md) · [English](README.en.md)

## Purpose

Resolves lexical forms using ES resources.

## Flow

```mermaid
flowchart TD
  n0["Text"]
  n1["normalization"]
  n2["tokens and lemmas"]
  n0 --> n1 --> n2
```

## Dependencies

- [vMAR.LSS.ES](https://github.com/RubenMoreValencia/vMAR.LSS.ES)

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_lexico.py build
python3 python/vmar_lss_lexico.py run -- "../vMAR.LSS.ES/resources/es" 'legacy' '--text' 'La evidencia confirma la mejora.'
```

```python
from vmar_lss_lexico import analyze
result = analyze('../vMAR.LSS.ES/resources/es', 'legacy', '--text', 'La evidencia confirma la mejora.')
```

From the project root, run examples with PYTHONPATH=python to enable imports.

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.

H22 adds contextual contracts and pilot validation. See docs/VALIDACION_H22.md and docs/CONTRATO_H22.md.

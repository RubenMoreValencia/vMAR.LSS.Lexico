# vMAR.LSS.Lexico

[Español](README.md) · [English](README.en.md)

## Función

Resuelve formas léxicas con recursos ES.

## Flujo

```mermaid
flowchart TD
  n0["Texto"]
  n1["normalización"]
  n2["tokens y lemas"]
  n0 --> n1 --> n2
```

## Dependencias

- [vMAR.LSS.ES](https://github.com/RubenMoreValencia/vMAR.LSS.ES)

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_lexico.py build
python3 python/vmar_lss_lexico.py run -- "../vMAR.LSS.ES/resources/es" 'legacy' '--text' 'La evidencia confirma la mejora.'
```

```python
from vmar_lss_lexico import analyze
result = analyze('../vMAR.LSS.ES/resources/es', 'legacy', '--text', 'La evidencia confirma la mejora.')
```

Desde la raíz, ejecuta los ejemplos con PYTHONPATH=python para habilitar las importaciones.

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.

## LSS-H22 · Candidato de validación

La revisión H22 añade contratos contextuales compatibles con las interfaces existentes. Consulte [la validación](docs/VALIDACION_H22.md) para el alcance y las limitaciones.

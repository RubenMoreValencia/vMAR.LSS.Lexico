# vMAR.LSS.Lexico

Motor léxico C23 de la familia vMAR.LSS. Candidata LSS-H04 0.1.0-h04.

## Alcance

Normalización española, tokenización con posiciones UTF-8 originales, resolución de palabras y lemas, variantes, reglas prudentes de flexión, desconocidos y atributos semánticos y funcionales. La resolución conserva el método, la regla y el número de candidatos de la prioridad elegida.

Se ofrecen dos perfiles. legacy reproduce las reglas históricas españolas de Lexico.DSNeuralRNAS. preserve conserva tildes y ñ. El perfil histórico usa la primera coincidencia en el orden de origen.

## Directorios

    vMAR_LSS_Proyecto/
      vMAR.LSS/          H02
      vMAR.LSS.ES/       H03
      vMAR.LSS.Lexico/   H04

Los proyectos anteriores se consumen desde los repositorios locales oficiales. CMake acepta VMAR_LSS_ES_SOURCE_DIR y, a través de la dependencia española, VMAR_LSS_SOURCE_DIR. No descarga fuentes automáticamente.

## Compilación en CLion o terminal

    cmake -S . -B build-h04 -DCMAKE_BUILD_TYPE=Debug
    cmake --build build-h04 --parallel
    ctest --test-dir build-h04 --output-on-failure
    ./build-h04/lss_lexico_cli ../vMAR.LSS.ES/resources/es legacy --text '¿La evidencia confirma la mejora del proceso?'

Con Python 3 se ejecuta la comparación adicional de referencia. El CLI devuelve CSV. Para procesar una entrada por línea se puede utilizar --batch con la entrada estándar.

## RStudio

Desde la raíz de vMAR.LSS.Lexico, después de compilar

    setwd("/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.Lexico")
    source("scripts/validar_H04.R", encoding = "UTF-8")

El script compara tokens, identificadores, lemas, métodos y reglas con las funciones originales de R. La prueba C/Python cubre además las entradas léxicas, variantes y ejemplos de flexión.

## Uso de la API

Cargar los recursos con lss_es_load, crear el motor con lss_lex_create y ejecutar lss_lex_analyze. Liberar primero el análisis, después el motor y finalmente el bundle español. Las cadenas de metadatos son vistas prestadas del bundle. Cada forma normalizada pertenece al resultado.

La documentación técnica está en docs/CONTRATOS_H04.md. La aceptación local de macOS y RStudio queda pendiente.

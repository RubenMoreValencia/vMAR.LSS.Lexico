# Validación LSS-H04

Se compiló con GCC 14.2 y C2x, advertencias estrictas. Las pruebas C pasaron. La comparación independiente Python–C pasó en 2711 tokens del banco, con palabras, lemas, variantes, flexiones y desconocidos. Se ejecutaron ASan y UBSan con detección de fugas desactivada por restricciones del entorno.

El banco utiliza los cinco CSV de H03 y un algoritmo independiente basado en las reglas históricas R. El oráculo R original está preparado en scripts/validar_H04.R. Queda pendiente su ejecución local, junto con CMake y CTest en macOS. El entorno de preparación carecía de R y CMake.

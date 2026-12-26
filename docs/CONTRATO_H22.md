# Contrato léxico H22

lss_lex_context_candidates devuelve candidatos por forma, lema o variante en orden de recurso, con prioridades 0, 1 y 2. Cada ID aparece una vez. La primera llamada con salida NULL y capacidad 0 consulta el tamaño. La segunda llena un arreglo del consumidor. La capacidad insuficiente devuelve LSS_LEX_CAPACITY sin escribir candidatos.

Las cadenas son vistas de los recursos y del motor. Liberar el motor y el paquete ES después de usar los candidatos. La categoría proviene del diccionario. Los demás rasgos requieren anotaciones verificadas del consumidor. El resolvedor común lss_ctx_resolve registra descartes y empates.

El perfil contextual conserva acentos y ñ. La API histórica conserva sus reglas previas, incluido el plegado de ñ en su perfil histórico. Las reglas flexivas históricas siguen disponibles mediante lss_lex_resolve. El nuevo enumerador no genera flexiones desconocidas.

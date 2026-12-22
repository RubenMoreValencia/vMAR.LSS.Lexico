# Contratos léxicos H04

## Resolución

El motor prepara formas y lemas normalizados en el orden de los CSV originales. Busca primero palabra, después lema y después variante. Si no encuentra coincidencia aplica, en el orden del R original, las transformaciones de ces, es, s, as, os y a. La búsqueda de flexiones examina palabra y lema por fila. Una ausencia produce no_registrado y sin_coincidencia.

El campo candidates cuenta las filas coincidentes en la prioridad seleccionada. No representa una probabilidad. La elección histórica de la primera fila puede conservar una ambigüedad. La desambiguación contextual se desarrollará en los hitos posteriores.

## Normalización

Ambos perfiles reconocen separadores de puntuación del perfil español y espacios ASCII. Se convierten a minúsculas las letras ASCII y las mayúsculas españolas acentuadas. legacy pliega áéíóúüñ a aeiouun y omite marcas combinantes U+0300–U+036F. preserve conserva los acentos y la ñ. Las demás letras Unicode se conservan. La normalización Unicode general y NFC quedan fuera de este contrato.

El perfil legacy reproduce la normalización histórica en el dominio español probado. La transliteración iconv del R puede variar para otros alfabetos y símbolos. Se deberán validar esos casos antes de ampliar la equivalencia declarada.

## Posiciones y evidencia

start y end son offsets de bytes UTF-8 sobre la fuente original, desde cero, con fin excluido. evidence reproduce la heurística R de peso semántico alto o medio y stopword distinto de si. La marca describe elegibilidad según la regla y requiere interpretación contextual posterior.

## Memoria

El bundle debe sobrevivir al motor y a todos los análisis. El análisis posee los tokens normalizados. Liberar con lss_lex_analysis_free. Para una resolución individual, liberar con lss_lex_result_clear. La cadena devuelta por lss_lex_normalize se libera con lss_lex_string_free.

Las cadenas de ID, lema y atributos son vistas del bundle. Las reglas pueden ser vistas del bundle o constantes de la biblioteca. No liberar estas vistas.

## Escalamiento

El motor consume vMAR.LSS.ES H03 y vMAR.LSS H02. La integración con ADTR, Prototypes, MLP y ML se realizará mediante adaptadores cuando las tareas y sus características estén definidas. Los experimentos de aprendizaje conservarán el motor histórico como referencia.

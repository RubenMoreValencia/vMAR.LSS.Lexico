# Run from the project root after building build-h04.
root <- normalizePath(".", mustWork = TRUE)
cli <- file.path(root, "build-h04", "lss_lexico_cli")
es <- normalizePath(file.path(root, "..", "vMAR.LSS.ES", "resources", "es"),
                    mustWork = TRUE)
stopifnot(file.exists(cli))
files <- sort(list.files(es, pattern = "\\.csv$", full.names = TRUE))
stopifnot(length(files) == 5L)
read_resource <- function(path) read.csv(path, encoding = "UTF-8",
  fileEncoding = "UTF-8", check.names = FALSE, colClasses = "character",
  na.strings = character(), stringsAsFactors = FALSE)
dic <- lapply(files, read_resource)
names(dic) <- c("lexico", "semantico", "funcional", "preguntas", "variantes")
source("reference/06_procesamiento_texto.R", encoding = "UTF-8")
texts <- c("¿La evidencia confirma la mejora del proceso?",
           "¡Niño, acción y memoria!", "llega llegaron llegar",
           "agua árboles emociones", "control aprendizaje evidencia",
           "zxqdesconocido", "casas luces procesos",
           "La calma llega después de la lluvia.")
input <- tempfile()
output <- tempfile()
writeLines(enc2utf8(texts), input, useBytes = TRUE)
status <- system2(cli, c(shQuote(es), "legacy", "--batch"),
                  stdin = input, stdout = output)
stopifnot(status == 0L)
actual <- read_resource(output)
unlink(c(input, output))
total <- 0L
for (i in seq_along(texts)) {
  tokens <- tokenizar_texto_ds(texts[i])
  got <- actual[as.integer(actual$text_index) == i, , drop = FALSE]
  stopifnot(identical(got$token, tokens))
  for (j in seq_along(tokens)) {
    ref <- resolver_forma_lexica_ds(tokens[j], diccionarios = dic)
    id <- if (is.na(ref$id_palabra)) "" else ref$id_palabra
    lemma <- if (is.na(ref$lema)) "" else ref$lema
    stopifnot(got$id[j] == id, got$lemma[j] == lemma,
              got$method[j] == ref$metodo, got$rule[j] == ref$regla)
    total <- total + 1L
  }
}
cat("LSS-H04 original R–C lexical oracle PASS:", total, "tokens\n")

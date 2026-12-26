# Ejecutar desde vMAR.LSS.Lexico. Configure LSS_H22_CLI si usa otra ruta.
root <- normalizePath(".", mustWork = TRUE)
cli <- Sys.getenv("LSS_H22_CLI", file.path(root, "build-h22", "lss_lex_context_cli"))
es <- normalizePath(file.path(root, "..", "vMAR.LSS.ES", "resources", "es"), mustWork = TRUE)
stopifnot(file.exists(cli))
leer <- function(p) read.csv(p, fileEncoding="UTF-8", encoding="UTF-8",
  colClasses="character", na.strings=character(), check.names=FALSE)
lex <- leer(file.path(es, "01_lexico_es_general_dsneuralrnas.csv"))
var <- leer(file.path(es, "05_variantes_lexicas_dsneuralrnas.csv"))
clave <- function(x) {
  x <- chartr("ABCDEFGHIJKLMNOPQRSTUVWXYZÁÉÍÓÚÜÑ", "abcdefghijklmnopqrstuvwxyzáéíóúüñ", enc2utf8(x))
  x <- gsub("\u2019", "'", x, fixed=TRUE)
  for (par in list(c("a\u0301","á"),c("e\u0301","é"),c("i\u0301","í"),
                   c("o\u0301","ó"),c("u\u0301","ú"),c("u\u0308","ü"),c("n\u0303","ñ")))
    x <- gsub(par[1], par[2], x, fixed=TRUE)
  x
}
formas <- clave(lex$palabra)
lemas <- clave(lex$lema)
variantes <- clave(var$forma)
candidatos <- function(token) {
  k <- clave(token)
  i <- match(var$id_palabra[variantes == k], lex$id_palabra)
  i <- i[!is.na(i)]
  pr <- rep(Inf, nrow(lex))
  pr[i] <- 2
  pr[lemas == k] <- 1
  pr[formas == k] <- 0
  ix <- which(is.finite(pr))
  data.frame(id=lex$id_palabra[ix], lemma=lex$lema[ix],
    method=c("diccionario","lema","variante")[pr[ix]+1],
    priority=as.character(pr[ix]), category=lex$categoria_gramatical[ix],
    stringsAsFactors=FALSE)
}
resolver <- function(c, categoria) {
  if (!nrow(c)) return(list(outcome="no_candidates", selected="-", state=character()))
  ok <- if (is.null(categoria)) rep(TRUE,nrow(c)) else c$category == categoria
  state <- ifelse(ok,"eligible","conflict")
  if (!any(ok)) return(list(outcome="insufficient",selected="-",state=state))
  best <- which(ok & as.integer(c$priority) == min(as.integer(c$priority[ok])))
  if (length(best)>1L) {
    state[best] <- "tied"
    return(list(outcome="ambiguous",selected="-",state=state))
  }
  state[best] <- "selected"
  list(outcome="resolved",selected=as.character(best-1L),state=state)
}
casos <- list(list("agua",NULL),list("AGUA","sustantivo"),list("agua","verbo"),
  list("llega",NULL),list("llegar",NULL),list("niño",NULL),
  list("nin\u0303o",NULL),list("ano",NULL),list("acción",NULL),
  list("zxqdesconocido",NULL),list("",NULL))
resultados <- lapply(seq_along(casos), function(i) {
  token <- casos[[i]][[1]]; categoria <- casos[[i]][[2]]
  args <- c(shQuote(es), shQuote(token), if (!is.null(categoria)) shQuote(categoria))
  lines <- suppressWarnings(system2(cli, args, stdout=TRUE))
  status <- attr(lines,"status")
  ref <- candidatos(token); decision <- resolver(ref,categoria)
  fields <- strsplit(lines,"\t",fixed=TRUE)
  valid <- is.null(status) && length(fields)==nrow(ref)+1L &&
    identical(fields[[1]],c("OUTCOME",decision$outcome,decision$selected))
  if (valid && nrow(ref)) for (j in seq_len(nrow(ref))) {
    expected <- c("CANDIDATE",unname(vapply(ref[j,,drop=FALSE], as.character, character(1))),decision$state[j])
    if (!identical(fields[[j+1L]],expected)) valid <- FALSE
  }
  data.frame(caso=i, token=token, categoria=if(is.null(categoria)) "" else categoria,
    esperado=decision$outcome, obtenido=if(length(fields)) fields[[1]][2] else "",
    aprobado=valid, stringsAsFactors=FALSE)
})
tabla <- do.call(rbind,resultados)
destino <- Sys.getenv("LSS_H22_RESULTS", "results/h22")
dir.create(destino,recursive=TRUE,showWarnings=FALSE)
write.csv(tabla,file.path(destino,"paridad_R.csv"),row.names=FALSE,fileEncoding="UTF-8")
print(tabla)
cat("LSS-H22",if(all(tabla$aprobado)) "PASS" else "FAIL",
    "casos",nrow(tabla),"aprobados",sum(tabla$aprobado),"fallidos",sum(!tabla$aprobado),"\n")
if (!all(tabla$aprobado)) stop("Paridad H22 fallida")

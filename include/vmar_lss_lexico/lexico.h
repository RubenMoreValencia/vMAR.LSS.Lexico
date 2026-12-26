#ifndef VMAR_LSS_LEXICO_H
#define VMAR_LSS_LEXICO_H
#include <stddef.h>
#include "vmar_lss/context.h"
#include "vmar_lss_es/resources.h"
#ifdef __cplusplus
extern "C" {
#endif
#define LSS_LEX_VERSION "0.1.1-h22-candidate"
typedef enum { LSS_LEX_LEGACY_ES=0, LSS_LEX_PRESERVE_ES=1 } lss_lex_profile;
typedef enum { LSS_LEX_OK=0,LSS_LEX_ARGUMENT=1,LSS_LEX_UTF8=2,LSS_LEX_MEMORY=3,LSS_LEX_CAPACITY=4 } lss_lex_status;
typedef struct lss_lex_engine lss_lex_engine;
typedef struct {
 char *normalized;
 size_t start,end; /* Original UTF-8 bytes, half-open. */
 const char *id,*lemma,*category,*semantic_type,*domain,*polarity,*emotion;
 const char *role,*dynamic_type,*semantic_weight,*functional_weight,*stopword;
 const char *method,*rule;
 size_t candidates; /* Matches at the selected priority, in source order. */
 int registered,evidence;
} lss_lex_result;
typedef struct {size_t count; lss_lex_result *items;} lss_lex_analysis;
/* Bundle is borrowed and must outlive the engine and all result views. */
lss_lex_status lss_lex_create(const lss_es_bundle *bundle,lss_lex_profile profile,lss_lex_engine **out);
void lss_lex_free(lss_lex_engine *engine);
lss_lex_status lss_lex_normalize(const char *text,lss_lex_profile profile,char **out);
void lss_lex_string_free(char *text);
/* normalized is owned by result; other strings are borrowed or static. */
lss_lex_status lss_lex_resolve(const lss_lex_engine *engine,const char *token,lss_lex_result *out);
/* Contextual v1 preserves accents and ñ and composes supported combining
   sequences. Returns all distinct matching IDs, in resource order. Candidate
   strings are borrowed until engine/bundle destruction. Category is populated;
   other features remain NULL until independently annotated by the caller.
   Query with out=NULL, capacity=0 to obtain needed. On insufficient capacity
   returns LSS_LEX_CAPACITY without writing candidates. Historical API unchanged. */
lss_lex_status lss_lex_context_candidates(const lss_lex_engine *engine,const char *token,
 lss_ctx_candidate *out,size_t capacity,size_t *needed);
void lss_lex_result_clear(lss_lex_result *result);
lss_lex_status lss_lex_analyze(const lss_lex_engine *engine,const char *text,lss_lex_analysis **out);
void lss_lex_analysis_free(lss_lex_analysis *analysis);
#ifdef __cplusplus
}
#endif
#endif

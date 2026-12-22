#include "vmar_lss_lexico/lexico.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv){
 CHECK(argc==2);
 lss_es_bundle *b=NULL;lss_es_error err;
 CHECK(lss_es_load(argv[1],&b,&err)==LSS_ES_OK);
 lss_lex_engine *e=NULL;
 CHECK(lss_lex_create(b,LSS_LEX_LEGACY_ES,&e)==LSS_LEX_OK);
 char *s=NULL;
 CHECK(lss_lex_normalize("¿NIÑO, acción!  ÁRBOL",LSS_LEX_LEGACY_ES,&s)==LSS_LEX_OK);
 CHECK(!strcmp(s,"nino accion arbol"));lss_lex_string_free(s);
 CHECK(lss_lex_normalize("¿NIÑO, acción!",LSS_LEX_PRESERVE_ES,&s)==LSS_LEX_OK);
 CHECK(!strcmp(s,"niño acción"));lss_lex_string_free(s);
 CHECK(lss_lex_normalize("\xc0\xaf",LSS_LEX_LEGACY_ES,&s)==LSS_LEX_UTF8);
 lss_lex_result r;
 CHECK(lss_lex_resolve(e,"agua",&r)==LSS_LEX_OK);
 CHECK(r.registered&&!strcmp(r.id,"P0001")&&!strcmp(r.method,"directo"));lss_lex_result_clear(&r);
 CHECK(lss_lex_resolve(e,"zxqdesconocido",&r)==LSS_LEX_OK);
 CHECK(!r.registered&&!strcmp(r.method,"no_registrado"));lss_lex_result_clear(&r);
 CHECK(lss_lex_resolve(e,"llega",&r)==LSS_LEX_OK);
 CHECK(r.registered);lss_lex_result_clear(&r);
 lss_lex_analysis *a=NULL;
 CHECK(lss_lex_analyze(e,"¿Niño ve sol!",&a)==LSS_LEX_OK);
 CHECK(a->count==3&&a->items[0].start==2&&a->items[0].end==7);
 CHECK(a->items[1].start==8&&a->items[1].end==10);
 lss_lex_analysis_free(a);
 CHECK(lss_lex_analyze(e," ¿? ",&a)==LSS_LEX_OK&&a->count==0);lss_lex_analysis_free(a);
 lss_lex_free(e);lss_es_free(b);
 puts("LSS-H04 lexical contracts PASS");return 0;
}

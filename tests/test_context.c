#include "vmar_lss_lexico/lexico.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv){
 CHECK(argc==2);lss_es_bundle *b=NULL;lss_es_error err;lss_lex_engine *e=NULL;
 CHECK(lss_es_load(argv[1],&b,&err)==LSS_ES_OK);
 CHECK(lss_lex_create(b,LSS_LEX_PRESERVE_ES,&e)==LSS_LEX_OK);
 size_t n=0;CHECK(lss_lex_context_candidates(e,"AGUA",NULL,0,&n)==LSS_LEX_OK&&n>0);
 lss_ctx_candidate *c=calloc(n,sizeof(*c));CHECK(c);
 CHECK(lss_lex_context_candidates(e,"agua",c,n-1,&n)==LSS_LEX_CAPACITY);
 CHECK(lss_lex_context_candidates(e,"agua",c,n,&n)==LSS_LEX_OK);
 CHECK(!strcmp(c[0].id,"P0001"));free(c);
 CHECK(lss_lex_context_candidates(e,"zxqdesconocido",NULL,0,&n)==LSS_LEX_OK&&n==0);
 CHECK(lss_lex_context_candidates(e,"\xc0\xaf",NULL,0,&n)==LSS_LEX_UTF8);
 size_t a=0,z=0;
 CHECK(lss_lex_context_candidates(e,"niño",NULL,0,&a)==LSS_LEX_OK);
 CHECK(lss_lex_context_candidates(e,"nin\xCC\x83o",NULL,0,&z)==LSS_LEX_OK&&a==z);
 CHECK(lss_lex_context_candidates(e,"ano",NULL,0,&a)==LSS_LEX_OK);
 CHECK(lss_lex_context_candidates(e,"año",NULL,0,&z)==LSS_LEX_OK);
 lss_lex_free(e);lss_es_free(b);puts("context lexical contracts PASS");return 0;
}

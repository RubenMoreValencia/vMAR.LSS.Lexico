#include "vmar_lss_lexico/lexico.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static const char *states[]={"conflict","eligible","selected","tied"};
static const char *outcomes[]={"resolved","ambiguous","insufficient","no_candidates"};
int main(int argc,char **argv){
 if(argc<3||argc>4){fprintf(stderr,"usage: %s RESOURCE_DIR TOKEN [CATEGORY]\n",argv[0]);return 2;}
 lss_es_bundle *b=NULL;lss_es_error err;lss_lex_engine *e=NULL;
 if(lss_es_load(argv[1],&b,&err)!=LSS_ES_OK)return 1;
 if(lss_lex_create(b,LSS_LEX_PRESERVE_ES,&e)!=LSS_LEX_OK){lss_es_free(b);return 1;}
 size_t n=0,sel=SIZE_MAX;lss_ctx_outcome outcome;
 if(lss_lex_context_candidates(e,argv[2],NULL,0,&n)!=LSS_LEX_OK){lss_lex_free(e);lss_es_free(b);return 1;}
 lss_ctx_candidate *c=n?calloc(n,sizeof(*c)):NULL;
 lss_ctx_decision *d=n?calloc(n,sizeof(*d)):NULL;
 if(n&&(!c||!d)){free(c);free(d);lss_lex_free(e);lss_es_free(b);return 1;}
 lss_ctx_features ctx={{0}};if(argc==4)ctx.value[LSS_CTX_CATEGORY]=argv[3];
 int rc=0;
 if(lss_lex_context_candidates(e,argv[2],c,n,&n)!=LSS_LEX_OK||
    lss_ctx_resolve(c,n,&ctx,d,&outcome,&sel))rc=1;
 else {
  printf("OUTCOME\t%s\t",outcomes[outcome]);
  if(sel==SIZE_MAX)puts("-");else printf("%zu\n",sel);
  for(size_t i=0;i<n;i++)printf("CANDIDATE\t%s\t%s\t%s\t%u\t%s\t%s\n",
   c[i].id,c[i].lemma,c[i].method,c[i].priority,c[i].features.value[0],states[d[i].state]);
 }
 free(c);free(d);lss_lex_free(e);lss_es_free(b);return rc;
}

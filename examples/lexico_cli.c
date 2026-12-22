#include "vmar_lss_lexico/lexico.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static void field(const char *s){
 putchar('"');if(s)for(;*s;s++){if(*s=='"')putchar('"');putchar((unsigned char)*s);}putchar('"');
}
static void header(void){
 puts("text_index,position,start,end,token,registered,id,lemma,method,rule,candidates,evidence,category,semantic_type,role");
}
static int analyze(const lss_lex_engine *e,const char *text,size_t index){
 lss_lex_analysis *a=NULL;
 if(lss_lex_analyze(e,text,&a)!=LSS_LEX_OK)return 1;
 for(size_t i=0;i<a->count;i++){
  lss_lex_result *r=&a->items[i];
  printf("%zu,%zu,%zu,%zu,",index,i+1,r->start,r->end);field(r->normalized);
  printf(",%d,",r->registered);field(r->id);putchar(',');field(r->lemma);
  putchar(',');field(r->method);putchar(',');field(r->rule);
  printf(",%zu,%d,",r->candidates,r->evidence);
  field(r->category);putchar(',');field(r->semantic_type);putchar(',');field(r->role);putchar('\n');
 }
 lss_lex_analysis_free(a);return 0;
}
int main(int argc,char **argv){
 if(argc<4||((strcmp(argv[3],"--text")||argc!=5)&&(strcmp(argv[3],"--batch")||argc!=4))){
  fprintf(stderr,"usage: %s RESOURCE_DIR legacy|preserve --text TEXT | --batch\n",argv[0]);return 2;
 }
 lss_lex_profile p;
 if(!strcmp(argv[2],"legacy"))p=LSS_LEX_LEGACY_ES;
 else if(!strcmp(argv[2],"preserve"))p=LSS_LEX_PRESERVE_ES;
 else return 2;
 lss_es_bundle *b=NULL;lss_es_error err;
 if(lss_es_load(argv[1],&b,&err)!=LSS_ES_OK){
  fprintf(stderr,"resource error %s table=%d row=%zu %s\n",lss_es_status_name(err.status),err.table,err.row,err.message);return 1;
 }
 lss_lex_engine *e=NULL;
 if(lss_lex_create(b,p,&e)!=LSS_LEX_OK){lss_es_free(b);return 1;}
 header();int rc=0;
 if(!strcmp(argv[3],"--text"))rc=analyze(e,argv[4],1);
 else {
  size_t cap=256,n=0,index=0;char *line=malloc(cap);int c;
  if(!line)rc=1;
  while(!rc&&(c=getchar())!=EOF){
   if(c=='\n'){
    if(n&&line[n-1]=='\r')n--;
    line[n]=0;rc=analyze(e,line,++index);n=0;continue;
   }
   if(c==0){rc=1;break;}
   if(n+1>=cap){
    if(cap>SIZE_MAX/2){rc=1;break;}
    cap*=2;char *q=realloc(line,cap);if(!q){rc=1;break;}line=q;
   }
   line[n++]=(char)c;
  }
  if(!rc&&ferror(stdin))rc=1;
  if(!rc&&n){if(line[n-1]=='\r')n--;line[n]=0;rc=analyze(e,line,++index);}
  free(line);
 }
 lss_lex_free(e);lss_es_free(b);return rc;
}

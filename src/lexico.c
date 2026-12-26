#include "vmar_lss_lexico/lexico.h"
#include "vmar_lss/lss.h"
#include "vmar_lss/infra.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct entry {
 const char *id,*lemma,*category,*semantic_type,*domain,*polarity,*emotion;
 const char *role,*dynamic_type,*semantic_weight,*functional_weight,*stopword;
 char *word_norm,*lemma_norm;
};
struct variant {char *norm; const char *id,*rule;};
struct lss_lex_engine {
 const lss_es_bundle *bundle; lss_lex_profile profile;
 size_t n,nv;struct entry *entries;struct variant *variants;
};
static int profile_ok(lss_lex_profile p){return p==LSS_LEX_LEGACY_ES||p==LSS_LEX_PRESERVE_ES;}
/* Input is validated UTF-8 before decoding. */
static uint32_t decode(const unsigned char *s,size_t *n){
 unsigned c=s[0];if(c<128){*n=1;return c;}
 if(c<224){*n=2;return ((c&31u)<<6)|(s[1]&63u);}
 if(c<240){*n=3;return ((c&15u)<<12)|((s[1]&63u)<<6)|(s[2]&63u);}
 *n=4;return ((c&7u)<<18)|((s[1]&63u)<<12)|((s[2]&63u)<<6)|(s[3]&63u);
}
static int separator(uint32_t c){
 if(c==0x00bf||c==0x00a1)return 1;
 if(c>127||c==0)return 0;
 return c==' '||c=='\t'||c=='\r'||c=='\n'||c=='\v'||c=='\f'||
        strchr("?!;:,.()[]{}\"'-_/",(int)c)!=NULL;
}
static uint32_t lower_es(uint32_t c){
 if(c>='A'&&c<='Z')return c+32;
 switch(c){
 case 0x00c1:return 0x00e1;case 0x00c9:return 0x00e9;
 case 0x00cd:return 0x00ed;case 0x00d3:return 0x00f3;
 case 0x00da:return 0x00fa;case 0x00dc:return 0x00fc;
 case 0x00d1:return 0x00f1;default:return c;
 }
}
static uint32_t fold_es(uint32_t c){
 switch(c){
 case 0x00e1:return 'a';case 0x00e9:return 'e';case 0x00ed:return 'i';
 case 0x00f3:return 'o';case 0x00fa:case 0x00fc:return 'u';case 0x00f1:return 'n';
 default:return c;
 }
}
static size_t encode(uint32_t c,char *p){
 if(c<128){p[0]=(char)c;return 1;}
 if(c<2048){p[0]=(char)(0xc0|(c>>6));p[1]=(char)(0x80|(c&63));return 2;}
 if(c<65536){p[0]=(char)(0xe0|(c>>12));p[1]=(char)(0x80|((c>>6)&63));p[2]=(char)(0x80|(c&63));return 3;}
 p[0]=(char)(0xf0|(c>>18));p[1]=(char)(0x80|((c>>12)&63));
 p[2]=(char)(0x80|((c>>6)&63));p[3]=(char)(0x80|(c&63));return 4;
}
lss_lex_status lss_lex_normalize(const char *text,lss_lex_profile profile,char **out){
 if(!out)return LSS_LEX_ARGUMENT;
 *out=NULL;if(!text||!profile_ok(profile))return LSS_LEX_ARGUMENT;
 size_t len=strlen(text);
 if(vmar_lss_utf8_validate(text,len)!=VMAR_LSS_OK)return LSS_LEX_UTF8;
 char *buf=malloc(len+1);if(!buf)return LSS_LEX_MEMORY;
 size_t w=0;int gap=0;
 for(size_t i=0;i<len;){
  size_t n;uint32_t c=decode((const unsigned char*)text+i,&n);i+=n;
  if(separator(c)){if(w)gap=1;continue;}
  c=lower_es(c);
  if(profile==LSS_LEX_LEGACY_ES){
   if(c>=0x0300&&c<=0x036f)continue;
   c=fold_es(c);
  }
  if(gap){buf[w++]=' ';gap=0;}
  w+=encode(c,buf+w);
 }
 buf[w]=0;*out=buf;return LSS_LEX_OK;
}
void lss_lex_string_free(char *s){free(s);}
static const char *value(const lss_es_bundle *b,int table,size_t row,const char *col){
 size_t n=lss_es_columns(b,table);
 for(size_t i=0;i<n;i++)if(!strcmp(lss_es_column(table,i),col))return lss_es_value(b,table,row,i);
 return NULL;
}
void lss_lex_free(lss_lex_engine *e){
 if(!e)return;
 if(e->entries)for(size_t i=0;i<e->n;i++){free(e->entries[i].word_norm);free(e->entries[i].lemma_norm);}
 if(e->variants)for(size_t i=0;i<e->nv;i++)free(e->variants[i].norm);
 free(e->entries);free(e->variants);free(e);
}
lss_lex_status lss_lex_create(const lss_es_bundle *b,lss_lex_profile p,lss_lex_engine **out){
 if(!out)return LSS_LEX_ARGUMENT;
 *out=NULL;if(!b||!profile_ok(p))return LSS_LEX_ARGUMENT;
 lss_lex_engine *e=calloc(1,sizeof(*e));if(!e)return LSS_LEX_MEMORY;
 e->bundle=b;e->profile=p;e->n=lss_es_rows(b,LSS_ES_LEXICON);e->nv=lss_es_rows(b,LSS_ES_VARIANTS);
 e->entries=calloc(e->n,sizeof(*e->entries));e->variants=calloc(e->nv,sizeof(*e->variants));
 if((e->n&&!e->entries)||(e->nv&&!e->variants)){lss_lex_free(e);return LSS_LEX_MEMORY;}
 for(size_t i=0;i<e->n;i++){
  struct entry *x=&e->entries[i];
  x->id=value(b,0,i,"id_palabra");x->lemma=value(b,0,i,"lema");
  x->category=value(b,0,i,"categoria_gramatical");
  x->semantic_weight=value(b,0,i,"peso_semantico");x->functional_weight=value(b,0,i,"peso_funcional");
  x->stopword=value(b,0,i,"procesar_como_stopword");
  x->semantic_type=lss_es_lookup(b,1,x->id,"tipo_semantico");x->domain=lss_es_lookup(b,1,x->id,"dominio");
  x->polarity=lss_es_lookup(b,1,x->id,"polaridad");x->emotion=lss_es_lookup(b,1,x->id,"emocion_asociada");
  x->role=lss_es_lookup(b,2,x->id,"rol_funcional");x->dynamic_type=lss_es_lookup(b,2,x->id,"tipo_dinamico");
  if(!x->id||!x->lemma||!x->category||!x->semantic_type||!x->role||!x->semantic_weight||
     !x->functional_weight||!x->stopword||!x->domain||!x->polarity||!x->emotion||!x->dynamic_type){
   lss_lex_free(e);return LSS_LEX_ARGUMENT;
  }
  lss_lex_status s=lss_lex_normalize(value(b,0,i,"palabra"),p,&x->word_norm);
  if(s==LSS_LEX_OK)s=lss_lex_normalize(x->lemma,p,&x->lemma_norm);
  if(s!=LSS_LEX_OK){lss_lex_free(e);return s;}
 }
 for(size_t i=0;i<e->nv;i++){
  struct variant *x=&e->variants[i];
  x->id=value(b,4,i,"id_palabra");x->rule=value(b,4,i,"regla");
  lss_lex_status s=lss_lex_normalize(value(b,4,i,"forma"),p,&x->norm);
  if(s!=LSS_LEX_OK){lss_lex_free(e);return s;}
 }
 *out=e;return LSS_LEX_OK;
}
static void assign(lss_lex_result *r,const struct entry *x,const char *method,const char *rule,size_t count){
 r->id=x->id;r->lemma=x->lemma;r->category=x->category;r->semantic_type=x->semantic_type;
 r->domain=x->domain;r->polarity=x->polarity;r->emotion=x->emotion;r->role=x->role;
 r->dynamic_type=x->dynamic_type;r->semantic_weight=x->semantic_weight;
 r->functional_weight=x->functional_weight;r->stopword=x->stopword;r->method=method;r->rule=rule;
 r->candidates=count;r->registered=1;
 r->evidence=(!strcmp(x->semantic_weight,"alto")||!strcmp(x->semantic_weight,"medio"))&&strcmp(x->stopword,"si")!=0;
}
static size_t match(const lss_lex_engine *e,const char *s,int mode,size_t *first){
 size_t n=0;
 for(size_t i=0;i<e->n;i++){
  int w=!strcmp(e->entries[i].word_norm,s),l=!strcmp(e->entries[i].lemma_norm,s);
  if((mode==0&&w)||(mode==1&&l)||(mode==2&&(w||l))){if(!n)*first=i;n++;}
 }
 return n;
}
static size_t scalar_count(const char *s){
 size_t n=0;for(const unsigned char *p=(const unsigned char*)s;*p;p++)if((*p&0xc0)!=0x80)n++;
 return n;
}
static int suffix(const char *s,const char *end){
 size_t n=strlen(s),m=strlen(end);return n>=m&&!strcmp(s+n-m,end);
}
static const struct entry *by_id(const lss_lex_engine *e,const char *id){
 for(size_t i=0;i<e->n;i++)if(!strcmp(e->entries[i].id,id))return &e->entries[i];
 return NULL;
}
void lss_lex_result_clear(lss_lex_result *r){if(r){free(r->normalized);memset(r,0,sizeof(*r));}}
lss_lex_status lss_lex_resolve(const lss_lex_engine *e,const char *token,lss_lex_result *r){
 if(!r)return LSS_LEX_ARGUMENT;
 memset(r,0,sizeof(*r));if(!e||!token)return LSS_LEX_ARGUMENT;
 lss_lex_status s=lss_lex_normalize(token,e->profile,&r->normalized);
 if(s!=LSS_LEX_OK)return s;
 r->end=strlen(token);r->method="no_registrado";r->rule="sin_coincidencia";
 size_t first=0,n=match(e,r->normalized,0,&first);
 if(n){assign(r,&e->entries[first],"directo","coincidencia_palabra_lexico",n);return LSS_LEX_OK;}
 n=match(e,r->normalized,1,&first);
 if(n){assign(r,&e->entries[first],"directo","coincidencia_lema_lexico",n);return LSS_LEX_OK;}
 size_t nv=0,vi=0;
 for(size_t i=0;i<e->nv;i++)if(!strcmp(e->variants[i].norm,r->normalized)){if(!nv)vi=i;nv++;}
 if(nv){
  const struct entry *x=by_id(e,e->variants[vi].id);
  if(x)assign(r,x,"variante",e->variants[vi].rule,nv);
  return LSS_LEX_OK;
 }
 const char *base=r->normalized;size_t len=strlen(base),nc=scalar_count(base);
 char *cand=malloc(len+2);if(!cand){lss_lex_result_clear(r);return LSS_LEX_MEMORY;}
 struct transform {const char *suffix,*replacement;size_t min;} rules[]={
  {"ces","z",0},{"es","",3},{"s","",2},{"as","o",3},{"as","a",3},
  {"os","o",3},{"a","o",2}
 };
 for(size_t i=0;i<sizeof(rules)/sizeof(rules[0]);i++){
  struct transform t=rules[i];
  if(nc<=t.min||!suffix(base,t.suffix))continue;
  size_t cut=len-strlen(t.suffix);memcpy(cand,base,cut);strcpy(cand+cut,t.replacement);
  if(!*cand)continue;
  n=match(e,cand,2,&first);
  if(n){assign(r,&e->entries[first],"regla_flexion","plural_genero_prudente",n);break;}
 }
 free(cand);return LSS_LEX_OK;
}
void lss_lex_analysis_free(lss_lex_analysis *a){
 if(!a)return;
 for(size_t i=0;i<a->count;i++)lss_lex_result_clear(&a->items[i]);
 free(a->items);free(a);
}
lss_lex_status lss_lex_analyze(const lss_lex_engine *e,const char *text,lss_lex_analysis **out){
 if(!out)return LSS_LEX_ARGUMENT;
 *out=NULL;if(!e||!text)return LSS_LEX_ARGUMENT;
 size_t len=strlen(text);
 if(vmar_lss_utf8_validate(text,len)!=VMAR_LSS_OK)return LSS_LEX_UTF8;
 lss_lex_analysis *a=calloc(1,sizeof(*a));if(!a)return LSS_LEX_MEMORY;
 size_t i=0,cap=0;
 while(i<len){
  size_t n;uint32_t c=decode((const unsigned char*)text+i,&n);
  if(separator(c)){i+=n;continue;}
  size_t start=i;
  while(i<len){
   c=decode((const unsigned char*)text+i,&n);
   if(separator(c))break;
   i+=n;
  }
  if(a->count==cap){
   size_t next=cap?cap*2:16;
   if(next<cap||next>SIZE_MAX/sizeof(*a->items)){lss_lex_analysis_free(a);return LSS_LEX_MEMORY;}
   void *p=realloc(a->items,next*sizeof(*a->items));
   if(!p){lss_lex_analysis_free(a);return LSS_LEX_MEMORY;}
   a->items=p;cap=next;
  }
  char *part=malloc(i-start+1);if(!part){lss_lex_analysis_free(a);return LSS_LEX_MEMORY;}
  memcpy(part,text+start,i-start);part[i-start]=0;
  lss_lex_status s=lss_lex_resolve(e,part,&a->items[a->count]);free(part);
  if(s!=LSS_LEX_OK){lss_lex_analysis_free(a);return s;}
  if(!*a->items[a->count].normalized){lss_lex_result_clear(&a->items[a->count]);continue;}
  a->items[a->count].start=start;a->items[a->count].end=i;a->count++;
 }
 *out=a;return LSS_LEX_OK;
}

/* Compare contextual keys without changing historical normalization. */
static lss_lex_status same_key(const char *s,const char *key,int *same){
 char *k=NULL;int st=lss_ctx_key(s,&k);
 if(st)return st==2?LSS_LEX_MEMORY:LSS_LEX_ARGUMENT;
 *same=!strcmp(k,key);vmar_lss_string_free(k);return LSS_LEX_OK;
}
lss_lex_status lss_lex_context_candidates(const lss_lex_engine *e,const char *token,
 lss_ctx_candidate *out,size_t capacity,size_t *needed){
 if(!needed)return LSS_LEX_ARGUMENT;
 *needed=0;if(!e||!token||(!out&&capacity))return LSS_LEX_ARGUMENT;
 char *key=NULL;int st=lss_ctx_key(token,&key);
 if(st)return st==2?LSS_LEX_MEMORY:LSS_LEX_UTF8;
 if(!*key){vmar_lss_string_free(key);return LSS_LEX_OK;}
 lss_ctx_candidate *tmp=e->n?calloc(e->n,sizeof(*tmp)):NULL;
 if(e->n&&!tmp){vmar_lss_string_free(key);return LSS_LEX_MEMORY;}
 size_t count=0;
 for(size_t i=0;i<e->n;i++){
  const struct entry *x=&e->entries[i];int same=0;unsigned priority=0;
  const char *method=NULL,*rule=NULL;
  lss_lex_status s=same_key(value(e->bundle,0,i,"palabra"),key,&same);
  if(s!=LSS_LEX_OK){free(tmp);vmar_lss_string_free(key);return s;}
  if(same){method="diccionario";rule="coincidencia_palabra_lexico";}
  if(!same){
   s=same_key(x->lemma,key,&same);
   if(s!=LSS_LEX_OK){free(tmp);vmar_lss_string_free(key);return s;}
   if(same){priority=1;method="lema";rule="coincidencia_lema_lexico";}
  }
  if(!same)for(size_t j=0;j<e->nv;j++){
   if(!e->variants[j].id||strcmp(x->id,e->variants[j].id))continue;
   s=same_key(value(e->bundle,4,j,"forma"),key,&same);
   if(s!=LSS_LEX_OK){free(tmp);vmar_lss_string_free(key);return s;}
   if(same){priority=2;method="variante";rule=e->variants[j].rule;break;}
  }
  if(same){
   lss_ctx_candidate c={0};
   c.id=x->id;c.lemma=x->lemma;c.method=method;c.evidence=rule;c.priority=priority;
   c.features.value[LSS_CTX_CATEGORY]=x->category;
   tmp[count++]=c;
  }
 }
 *needed=count;
 if(out&&capacity>=count&&count)memcpy(out,tmp,count*sizeof(*tmp));
 free(tmp);vmar_lss_string_free(key);
 if(!out&&capacity==0)return LSS_LEX_OK;
 return capacity<count?LSS_LEX_CAPACITY:LSS_LEX_OK;
}

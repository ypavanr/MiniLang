#include "ast.h"
#include <stdlib.h>
#include <string.h>

static AST *node(NodeKind k){ AST *n = (AST*)calloc(1, sizeof(AST)); n->kind=k; return n; }
static char *sdup(const char *s){ size_t n=strlen(s)+1; char *p=(char*)malloc(n); memcpy(p,s,n); return p; }

AST *mk_int(int v){ AST *n=node(ND_INT); n->ival=v; return n; }
AST *mk_ident(char *s){ AST *n=node(ND_IDENT); n->sval=s; return n; }
AST *mk_un(NodeKind k, AST *x){ AST *n=node(k); n->a=x; return n; }
AST *mk_bin(NodeKind k, AST *l, AST *r){ AST *n=node(k); n->a=l; n->b=r; return n; }
AST *mk_seq(AST *l, AST *r){ AST *n=node(ND_SEQ); n->a=l; n->b=r; return n; }
AST *mk_let(char *name, AST *expr){ AST *n=node(ND_LET); n->sval=name; n->a=expr; return n; }
AST *mk_assign(char *name, AST *expr){ AST *n=node(ND_ASSIGN); n->sval=name; n->a=expr; return n; }
AST *mk_print(AST *expr){ AST *n=node(ND_PRINT); n->a=expr; return n; }
AST *mk_if(AST *cond, AST *tbranch, AST *ebranch){ AST *n=node(ND_IF); n->a=cond; n->b=tbranch; n->c=ebranch; return n; }
AST *mk_while(AST *cond, AST *body){ AST *n=node(ND_WHILE); n->a=cond; n->b=body; return n; }

void symtab_init(SymTab *st){ st->head=NULL; }
static Sym* sym_find(SymTab *st, const char *name){
  for(Sym *p=st->head;p;p=p->next) if(strcmp(p->name,name)==0) return p;
  return NULL;
}
int symtab_get(SymTab *st, const char *name, int *out){
  Sym *s=sym_find(st,name); if(!s) return 0; *out=s->value; return 1;
}
void symtab_set(SymTab *st, const char *name, int value, int must_exist){
  Sym *s=sym_find(st,name);
  if(!s){
    if(must_exist){
      fprintf(stderr,"Undefined variable '%s'\n",name);
      exit(1);
    }
    s=(Sym*)calloc(1,sizeof(Sym));
    s->name=sdup(name);
    s->next=st->head; st->head=s;
  }
  s->value=value;
}

static int eval_bool(int x){ return x!=0; }

int eval(AST *n, SymTab *st){
  if(!n) return 0;
  switch(n->kind){
    case ND_SEQ:   eval(n->a,st); return eval(n->b,st);
    case ND_LET:   { int v=eval(n->a,st); symtab_set(st,n->sval,v,0); return v; }
    case ND_ASSIGN:{ int v=eval(n->a,st); symtab_set(st,n->sval,v,1); return v; }
    case ND_PRINT: { int v=eval(n->a,st); printf("%d\n",v); return v; }

    case ND_IF: {
      int c=eval(n->a,st);
      if(eval_bool(c)) return eval(n->b,st);
      else            return eval(n->c,st);
    }
    case ND_WHILE: {
      int last=0;
      while(eval_bool(eval(n->a,st))) last=eval(n->b,st);
      return last;
    }

    case ND_INT:   return n->ival;
    case ND_IDENT: {
      int v; if(!symtab_get(st,n->sval,&v)){ fprintf(stderr,"Undefined '%s'\n",n->sval); exit(1); }
      return v;
    }
    case ND_PLUS:  return eval(n->a,st)+eval(n->b,st);
    case ND_MINUS: return eval(n->a,st)-eval(n->b,st);
    case ND_MUL:   return eval(n->a,st)*eval(n->b,st);
    case ND_DIV:   return eval(n->a,st)/eval(n->b,st);
    case ND_MOD:   return eval(n->a,st)%eval(n->b,st);

    case ND_EQ:    return eval(n->a,st)==eval(n->b,st);
    case ND_NEQ:   return eval(n->a,st)!=eval(n->b,st);
    case ND_LT:    return eval(n->a,st)< eval(n->b,st);
    case ND_LE:    return eval(n->a,st)<=eval(n->b,st);
    case ND_GT:    return eval(n->a,st)> eval(n->b,st);
    case ND_GE:    return eval(n->a,st)>=eval(n->b,st);
    case ND_AND:   return eval_bool(eval(n->a,st)) && eval_bool(eval(n->b,st));
    case ND_OR:    return eval_bool(eval(n->a,st)) || eval_bool(eval(n->b,st));
    case ND_NOT:   return !eval_bool(eval(n->a,st));
    case ND_UMINUS:return -eval(n->a,st);
  }
  return 0;
}

static void free_str(char *s){ if(s) free(s); }

void ast_free(AST *n){
  if(!n) return;
  ast_free(n->a); ast_free(n->b); ast_free(n->c);
  if(n->kind==ND_IDENT) free_str(n->sval);
  free(n);
}
    
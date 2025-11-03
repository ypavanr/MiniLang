#ifndef MINILANG_AST_H
#define MINILANG_AST_H

#include <stdio.h>

typedef enum {
  ND_SEQ, ND_LET, ND_ASSIGN, ND_PRINT, ND_IF, ND_WHILE,
  ND_INT, ND_IDENT,
  ND_PLUS, ND_MINUS, ND_MUL, ND_DIV, ND_MOD,
  ND_EQ, ND_NEQ, ND_LT, ND_LE, ND_GT, ND_GE,
  ND_AND, ND_OR, ND_NOT, ND_UMINUS
} NodeKind;

typedef struct AST {
  NodeKind kind;
  int ival;        
  char *sval;      
  struct AST *a, *b, *c; 
} AST;

AST *mk_int(int v);
AST *mk_ident(char *s);
AST *mk_un(NodeKind k, AST *x);
AST *mk_bin(NodeKind k, AST *l, AST *r);
AST *mk_seq(AST *l, AST *r);
AST *mk_let(char *name, AST *expr);
AST *mk_assign(char *name, AST *expr);
AST *mk_print(AST *expr);
AST *mk_if(AST *cond, AST *tbranch, AST *ebranch);
AST *mk_while(AST *cond, AST *body);

typedef struct Sym {
  char *name;
  int value;
  struct Sym *next;
} Sym;

typedef struct {
  Sym *head;
} SymTab;

void symtab_init(SymTab *st);
int  symtab_get(SymTab *st, const char *name, int *out);
void symtab_set(SymTab *st, const char *name, int value, int must_exist);

int eval(AST *n, SymTab *st);   
void ast_free(AST *n);

#endif

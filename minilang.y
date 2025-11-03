%{
  #include <stdio.h>
  #include <stdlib.h>
  #include "ast.h"

  void yyerror(const char* s);
  int yylex(void);

  AST *root = NULL;
%}

/* yylval union */
%union {
  int ival;
  char* sval;
  AST* node;
}

/* tokens with value types */
%token LET IF THEN ELSE END WHILE DO PRINT
%token <sval> IDENT
%token <ival> INT_LIT
%token ASSIGN EQ NEQ LT LE GT GE AND OR NOT
%token PLUS MINUS MUL DIV MOD LPAREN RPAREN SEMI

/* precedence */
%left OR
%left AND
%left EQ NEQ LT LE GT GE
%left PLUS MINUS
%left MUL DIV MOD
%right NOT
%right UMINUS

/* nonterm types */
%type <node> Program StmtList Stmt Expr

%%

Program     : StmtList              { root = $1; }
            ;

StmtList    : StmtList Stmt         { $$ = mk_seq($1,$2); }
            | /* empty */           { $$ = NULL; }
            ;

Stmt        : LET IDENT ASSIGN Expr SEMI     { $$ = mk_let($2,$4); }
            | IDENT ASSIGN Expr SEMI         { $$ = mk_assign($1,$3); }
            | PRINT Expr SEMI                { $$ = mk_print($2); }
            | IF LPAREN Expr RPAREN THEN StmtList ELSE StmtList END
                                              { $$ = mk_if($3,$6,$8); }
            | WHILE LPAREN Expr RPAREN DO StmtList END
                                              { $$ = mk_while($3,$6); }
            ;

Expr        : Expr OR  Expr          { $$ = mk_bin(ND_OR,$1,$3); }
            | Expr AND Expr          { $$ = mk_bin(ND_AND,$1,$3); }
            | Expr EQ  Expr          { $$ = mk_bin(ND_EQ,$1,$3); }
            | Expr NEQ Expr          { $$ = mk_bin(ND_NEQ,$1,$3); }
            | Expr LT  Expr          { $$ = mk_bin(ND_LT,$1,$3); }
            | Expr LE  Expr          { $$ = mk_bin(ND_LE,$1,$3); }
            | Expr GT  Expr          { $$ = mk_bin(ND_GT,$1,$3); }
            | Expr GE  Expr          { $$ = mk_bin(ND_GE,$1,$3); }
            | Expr PLUS  Expr        { $$ = mk_bin(ND_PLUS,$1,$3); }
            | Expr MINUS Expr        { $$ = mk_bin(ND_MINUS,$1,$3); }
            | Expr MUL   Expr        { $$ = mk_bin(ND_MUL,$1,$3); }
            | Expr DIV   Expr        { $$ = mk_bin(ND_DIV,$1,$3); }
            | Expr MOD   Expr        { $$ = mk_bin(ND_MOD,$1,$3); }
            | NOT Expr               { $$ = mk_un(ND_NOT,$2); }
            | MINUS Expr %prec UMINUS{ $$ = mk_un(ND_UMINUS,$2); }
            | LPAREN Expr RPAREN     { $$ = $2; }
            | IDENT                  { $$ = mk_ident($1); }
            | INT_LIT                { $$ = mk_int($1); }
            ;

%%

void yyerror(const char* s){ fprintf(stderr, "Parse error: %s\n", s); }

int main(void){
  if(yyparse()==0){
    SymTab st; symtab_init(&st);
    eval(root, &st);              // run program (prints during ND_PRINT)
    ast_free(root);
    return 0;
  }
  return 1;
}

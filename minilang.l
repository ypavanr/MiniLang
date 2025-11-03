%option noyywrap
%{
  #include <stdlib.h>
  #include <string.h>
  #include "ast.h"
  #include "minilang.tab.h"   /* token enums + yylval union */
%}

WS          [ \t\r\n]+
ID          [A-Za-z_][A-Za-z0-9_]*
INT         0|[1-9][0-9]*
COMMENT     \/\/[^\n]*

%%

{WS}            ;
{COMMENT}       ;

"let"           return LET;
"if"            return IF;
"then"          return THEN;
"else"          return ELSE;
"end"           return END;
"while"         return WHILE;
"do"            return DO;
"print"         return PRINT;

"=="            return EQ;
"!="            return NEQ;
"<="            return LE;
">="            return GE;
"&&"            return AND;
"||"            return OR;

"="             return ASSIGN;
"<"             return LT;
">"             return GT;
"!"             return NOT;
"+"             return PLUS;
"-"             return MINUS;
"*"             return MUL;
"/"             return DIV;
"%"             return MOD;

"("             return LPAREN;
")"             return RPAREN;
";"             return SEMI;

{INT}           { yylval.ival = atoi(yytext); return INT_LIT; }
{ID}            { yylval.sval = strdup(yytext); return IDENT; }

.               { return *yytext; }

%%

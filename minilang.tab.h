/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     LET = 258,
     IF = 259,
     THEN = 260,
     ELSE = 261,
     END = 262,
     WHILE = 263,
     DO = 264,
     PRINT = 265,
     IDENT = 266,
     INT_LIT = 267,
     ASSIGN = 268,
     EQ = 269,
     NEQ = 270,
     LT = 271,
     LE = 272,
     GT = 273,
     GE = 274,
     AND = 275,
     OR = 276,
     NOT = 277,
     PLUS = 278,
     MINUS = 279,
     MUL = 280,
     DIV = 281,
     MOD = 282,
     LPAREN = 283,
     RPAREN = 284,
     SEMI = 285,
     UMINUS = 286
   };
#endif
/* Tokens.  */
#define LET 258
#define IF 259
#define THEN 260
#define ELSE 261
#define END 262
#define WHILE 263
#define DO 264
#define PRINT 265
#define IDENT 266
#define INT_LIT 267
#define ASSIGN 268
#define EQ 269
#define NEQ 270
#define LT 271
#define LE 272
#define GT 273
#define GE 274
#define AND 275
#define OR 276
#define NOT 277
#define PLUS 278
#define MINUS 279
#define MUL 280
#define DIV 281
#define MOD 282
#define LPAREN 283
#define RPAREN 284
#define SEMI 285
#define UMINUS 286




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 13 "minilang.y"
{
  int ival;
  char* sval;
  AST* node;
}
/* Line 1529 of yacc.c.  */
#line 117 "minilang.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;


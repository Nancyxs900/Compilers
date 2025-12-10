%{
#include "Node.h"
#include "AST.h"
#include <stdio.h>
#include <iostream>
#include <cstring>
#include <FlexLexer.h>
%}

%require "3.7.4"
%language "C++"
%defines "include/spl.parser.h"
%output "src/spl.parser.cpp"
%define api.parser.class {Parser}
%define api.namespace {splc}
%define api.value.type variant
%parse-param {Scanner* scanner}
%debug

%{
Program program;

/* return a vector with one element */
template< typename T >
vector<T> elem ( T x ) {
  return vector<T>({ x });
}

Stmt empty_block = mkBlockSt(vector<Stmt>());
%}
 
%code requires {
#include "Node.h"
#include "AST.h"

namespace splc { class Scanner; }
}

%code {
#include "scanner.h"
#define yylex(x) scanner->lex(x)
}

/* terminals */
%token AND ARRAY BOOLEAN BY DEF DIV ELSE EQUAL EXIT FALSE FLOAT FOR FUNCTION
%token IF INT LOOP MOD NOT OR PRINT READ RETURN STRING TO TRUE TYPE VAR WHILE
%token PLUS MINUS TIMES LT LEQ GT GEQ EQ NEQ COLON SEMI ARROW
%token COMMA SHARP DOT LP RP LB RB LSB RSB UMINUS

/* terminals with values */
%token ID STRING_LITERAL INTEGER_LITERAL FLOAT_LITERAL
%type <string>  ID STRING_LITERAL
%type <int>     INTEGER_LITERAL
%type <float>   FLOAT_LITERAL

/* precedences least to highest per instructions */
%left OR
%left AND
%nonassoc EQ NEQ LT LEQ GT GEQ
%left PLUS MINUS
%left TIMES DIV MOD
%right NOT
%right UMINUS
%nonassoc IFX
%nonassoc ELSE

/* ... */

/* non-terminals */
%nterm <Program>                    program
%nterm <Stmt>                       stmt stmt_or_def def 
%nterm <vector<Stmt>>               stmts stmts_opt
%nterm <Expr>                       expr lvalue expr_or expr_and expr_cmp expr_add expr_mul expr_un expr_postfix primary
%nterm <vector<Expr>>               expr_list expr_list_opt lvalue_list 
%nterm <Type>                       type 
%nterm <BlockSt>                    block
%nterm <vector<tuple<string,Type>>> param_list param_list_opt field_list non_empty_param_list non_empty_field_list
%nterm <vector<tuple<string,Expr>>>  record_list
%nterm <vector<Type>>               type_list non_empty_type_list
%nterm                              optional_semi


%%

program: stmts { $$ = mkProgram(mkBlockSt($1)); program = $$; };

stmt: lvalue EQUAL expr SEMI       { $$ = mkAssignSt($1,$3); }
    /* add other statement forms as needed */
    /* procedure call */
    | ID LP RP SEMI                                   { $$ = mkCallSt($1, vector<Expr>()); }
    | ID LP expr_list RP SEMI                         { $$ = mkCallSt($1, $3); }

    /* block  */
    | block                                           { $$ = $1; }
    | block SEMI                                      { $$ = $1; }

    /* read statement */
    | READ LP lvalue_list RP SEMI                     { $$ = mkReadSt($3); }

    /* print statement */
    | PRINT LP expr_list_opt RP SEMI                  { $$ = mkPrintSt($3); }

    /* if-then / if-then-else */
    | IF LP expr RP stmt %prec IFX                             { $$ = mkIfSt($3, $5, empty_block); }
    | IF LP expr RP stmt ELSE stmt                    { $$ = mkIfSt($3, $5, $7); }

    /* for loop */
    | FOR LP ID EQUAL expr TO expr RP stmt            { $$ = mkForSt($3, $5, $7, mkIntConst(1), $9); }
    | FOR LP ID EQUAL expr TO expr BY expr RP stmt    { $$ = mkForSt($3, $5, $7, $9, $11); }

    /* while loop */
    | WHILE LP expr RP stmt                           { $$ = mkWhileSt($3, $5); }

    /* infinite loop */
    | LOOP stmt                                       { $$ = mkLoopSt($2); }

    /* exit */
    | EXIT SEMI                                       { $$ = mkExitSt(); }

    /* return */
    | RETURN SEMI                                     { $$ = mkReturnSt(); }
    | RETURN expr SEMI                                { $$ = mkReturnValueSt($2); }
    ;

    lvalue_list:
      lvalue                        { $$ = elem($1); }
    | lvalue_list COMMA lvalue      { $1.push_back($3); $$ = $1; }
    ;


/* Sequence of statements */
stmts: stmts stmt_or_def         { $1.push_back($2); $$ = $1; }
    | stmt_or_def                { $$ = vector<Stmt>({$1}); }
    ;
stmts_opt:
      /* empty */                   { $$ = vector<Stmt>(); }
    | stmts                          { $$ = $1; }
    ;

stmt_or_def : stmt            { $$ = $1; }
    | def                     { $$ = $1; }
    ;
block : LB stmts_opt RB { $$ = mkBlockSt($2); };

optional_semi:
    /* empty */
  | SEMI
  ;

def: VAR ID COLON type EQUAL expr SEMI    { $$ = mkVarDef($2, $4, $6); }
    | VAR ID COLON type SEMI            { $$ = mkVarDef($2, $4, mkNullExp()); }
    | VAR ID EQUAL expr SEMI            { $$ = mkVarDef($2, mkAnyType(), $4); }
    | TYPE ID EQUAL type SEMI           { $$ = mkTypeDef($2, $4); }
    

    | DEF ID LP param_list_opt RP block optional_semi
          { $$ = mkFuncDef($2, $4, mkNoType(), $6); }


    | DEF ID LP param_list_opt RP COLON type block optional_semi
          { $$ = mkFuncDef($2, $4, $7, $8); }


    | DEF ID LP param_list_opt RP ARROW type block optional_semi
          { $$ = mkFuncDef($2, $4, $7, $8); }


/* Lvalues for assignments */
lvalue: ID                              { $$ = mkVar($1); }
      | lvalue LSB expr RSB             { $$ = mkArrayDeref($1, $3); }
      | lvalue DOT ID                   { $$ = mkRecordDeref($1, $3); }
      | lvalue SHARP INTEGER_LITERAL    { $$ = mkTupleDeref($1, $3); }
      ;
expr_list_opt:
    /* empty */ { $$ = vector<Expr>(); }
  | expr_list
  ;


expr_list: expr                  { $$ = vector<Expr>({$1}); }
         | expr_list COMMA expr  { $1.push_back($3); $$ = $1; }
         ;

param_list_opt:  /* empty */             { $$ = vector<tuple<string,Type>>(); }
              | param_list              { $$ = $1; }
              ;

param_list: non_empty_param_list
    ;

non_empty_param_list:
                    ID COLON type { $$ = vector<tuple<string,Type>>{ make_tuple($1,$3) }; }
                    | non_empty_param_list COMMA ID COLON type { $1.push_back(make_tuple($3,$5)); $$ = $1; }
                    ;

record_list: ID EQUAL expr { $$ = vector<tuple<string, Expr>>{ make_tuple($1,$3) }; }
           | record_list COMMA ID EQUAL expr { $1.push_back(make_tuple($3,$5)); $$ = $1; }
           ;


type: INT     { $$ = mkIntType(); }
    | FLOAT   { $$ = mkFloatType(); }
    | STRING  { $$ = mkStringType(); }
    | BOOLEAN { $$ = mkBooleanType(); }
    | TYPE    { $$ = mkAnyType(); }
    | ID      {  $$ = mkNamedType($1); }
    | ARRAY LSB type RSB           { $$ = mkArrayType($3); }        /* '[' -> LB, ']' -> RB */
    | LB field_list RB         { $$ = mkRecordType($2); }       /* '{' -> LCB, '}' -> RCB */
    | LP type_list RP { 
      if ($2.size() == 0) { $$ = mkNoType(); } // '()' becomes NoType
      else if ($2.size() == 1) { $$ = $2[0]; } // (int) is just IntType
      else { $$ = mkTupleType($2); }
    }
    | LP type_list RP ARROW type { $$ = mkFunctionType($2, $5); } /* '->' -> ARROW */
    ;

field_list: non_empty_field_list
  ;

non_empty_field_list:
    ID COLON type { $$ = vector<tuple<string, Type>>{ make_tuple($1, $3) }; }
  | non_empty_field_list COMMA ID COLON type { $1.push_back(make_tuple($3, $5)); $$ = $1; }
  ;

type_list:
    /* empty */ { $$ = vector<Type>(); }
  | non_empty_type_list
  ;

non_empty_type_list:
    type { $$ = vector<Type>{$1}; }
  | non_empty_type_list COMMA type { $1.push_back($3); $$ = $1; }
  ;
    

/* ======================= */
/* Refactored expression rules with precedence after the 50th time */
/* ======================= */

expr: expr_or { $$ = $1; };

expr_or: expr_or OR expr_and   { $$ = mkBinOpExp("or", $1, $3); }
       | expr_and              { $$ = $1; }
       ;

expr_and: expr_and AND expr_cmp { $$ = mkBinOpExp("and", $1, $3); }
        | expr_cmp              { $$ = $1; }
        ;

expr_cmp: expr_add LT  expr_add { $$ = mkBinOpExp("lt", $1, $3); }
        | expr_add LEQ expr_add { $$ = mkBinOpExp("leq", $1, $3); }
        | expr_add GT  expr_add { $$ = mkBinOpExp("gt", $1, $3); }
        | expr_add GEQ expr_add { $$ = mkBinOpExp("geq", $1, $3); }
        | expr_add EQ  expr_add { $$ = mkBinOpExp("eq", $1, $3); }
        | expr_add NEQ expr_add { $$ = mkBinOpExp("neq", $1, $3); }
        | expr_add              { $$ = $1; }
        ;

expr_add: expr_add PLUS  expr_mul { $$ = mkBinOpExp("plus", $1, $3); }
        | expr_add MINUS expr_mul { $$ = mkBinOpExp("minus", $1, $3); }
        | expr_mul               { $$ = $1; }
        ;

expr_mul: expr_mul TIMES expr_un { $$ = mkBinOpExp("times", $1, $3); }
        | expr_mul DIV   expr_un { $$ = mkBinOpExp("div", $1, $3); }
        | expr_mul MOD   expr_un { $$ = mkBinOpExp("mod", $1, $3); }
        | expr_un               { $$ = $1; }
        ;

expr_un: NOT expr_un            { $$ = mkUnOpExp("not", $2); }
       | MINUS expr_un %prec UMINUS { $$ = mkUnOpExp("minus", $2); }
       | expr_postfix           { $$ = $1; }
       ;

expr_postfix:
      primary
    | expr_postfix DOT ID           { $$ = mkRecordDeref($1, $3); }
    | expr_postfix SHARP INTEGER_LITERAL { $$ = mkTupleDeref($1, $3); }
    | expr_postfix LSB expr RSB     { $$ = mkArrayDeref($1, $3); }
    ;



primary: ID                         { $$ = mkVar($1); }
       | INTEGER_LITERAL            { $$ = mkIntConst($1); }
       | FLOAT_LITERAL              { $$ = mkFloatConst($1); }
       | STRING_LITERAL             { 
                                        string s = $1;
                                        if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
                                            s = s.substr(1, s.size()-2);
                                        $$ = mkStringConst(s); 
                                    }
       | TRUE                       { $$ = mkBooleanConst(true); }
       | FALSE                      { $$ = mkBooleanConst(false); }
       | LP RP                      { $$ = mkNullExp(); }
       | LP expr_list RP             { $$ = mkTupleExp($2); }
       | ID LP RP                    { $$ = mkCallExp($1, vector<Expr>()); }
       | ID LP expr_list RP          { $$ = mkCallExp($1, $3); }
       | ARRAY LP expr COMMA expr RP { $$ = mkArrayGen($3, $5); }
       | LB record_list RB           { $$ = mkRecordExp($2); }
       | LSB expr_list RSB           { $$ = mkArrayExp($2); }
       | FUNCTION LP param_list_opt RP COLON type block { $$ = mkFunctionExp($3,$6,$7); }
       ;


/* ... */

%%

/* Error reporting: keep your existing implementation ; aka dont delete*/
void splc::Parser::error ( const string &msg ) {
  throw runtime_error(msg+" ("+to_string(line_number)+":"
       +to_string(position)+") at token '"+scanner->YYText()+"'");
}

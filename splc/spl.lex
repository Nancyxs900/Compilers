%{
#include <string>
#include <iostream>
#include "spl.parser.h"
#include "scanner.h"


#define YY_DECL int splc::Scanner::lex ( splc::Parser::semantic_type* yylval )

int line_number = 1;
int position = 0;
static std::string string_buf;  // might be used later

extern bool trace_scanner;

inline int _token ( int id, const string &name, const char* text, int length ) {
  position += length;
  if (trace_scanner)
    cout << line_number << ":" << position << "\t" << text
	 << "\t" << string(name) << endl;
  return id;
}

#define token(k) _token(Parser::token::k,#k,yytext,yyleng)

void scanner_error ( const string &msg ) {
  throw runtime_error("Scanner error at "+to_string(line_number)+":"
		      +to_string(position)+": "+msg);
}



%}

%option c++ noyywrap

%x COMMENT
/* %x STRING */

DIGIT       [0-9]
INT         {DIGIT}+
FRAC        {DIGIT}*
EXP         ([eE][+-]?{DIGIT}+)
FLOAT       {DIGIT}+"."{FRAC}({EXP})?
ID_START    [A-Za-z_]
ID_PART     [A-Za-z0-9_]
IDENT       {ID_START}{ID_PART}*
%%


[ \t\r]+          { position += yyleng; }
\n                { line_number++; position = 0; }

"//".*               { /* ignore single-line comments (resulted in error in project2.txt) */ position += yyleng; }

"/*"              { BEGIN(COMMENT); position += yyleng; }
<COMMENT>[^*\n]+  { position += yyleng; }
<COMMENT>\n       { line_number++; position = 0; }
<COMMENT>"*"+"/"  { position += yyleng; BEGIN(INITIAL); }
<COMMENT>"*"+     { position += yyleng; }
<COMMENT><<EOF>>  { scanner_error("Unterminated comment"); }


\"([^\"\\\n]|\\.)*\" {
    yylval->emplace<std::string>(std::string(yytext));
    position += yyleng;
    return token(STRING_LITERAL);
}


"and"       { return token(AND); }
"array"     { return token(ARRAY); }
"boolean"   { return token(BOOLEAN); }
"by"        { return token(BY); }
"def"       { return token(DEF); }
"div"       { return token(DIV); }
"else"      { return token(ELSE); }
"equal"     { return token(EQUAL); }
"exit"      { return token(EXIT); }
"false"     { return token(FALSE); }
"float"     { return token(FLOAT); }
"for"       { return token(FOR); }
"function"  { return token(FUNCTION); }
"if"        { return token(IF); }
"int"       { return token(INT); }
"loop"      { return token(LOOP); }
"mod"       { return token(MOD); }
"not"       { return token(NOT); }
"or"        { return token(OR); }
"print"     { return token(PRINT); }
"read"      { return token(READ); }
"return"    { return token(RETURN); }
"string"    { return token(STRING); }
"to"        { return token(TO); }
"true"      { return token(TRUE); }

"type"      { return token(TYPE); }
"var"       { return token(VAR); }
"while"     { return token(WHILE); }


{FLOAT}     {
               try {
                 float v = std::stof(std::string(yytext));
                 yylval->emplace<float>(v);
               } catch (...) { scanner_error("Bad float literal"); }
               return token(FLOAT_LITERAL);
            }

{INT}       {
               long v = atol(yytext);
               yylval->emplace<int>((int)v);
               return token(INTEGER_LITERAL);
            }


{IDENT}     {
               std::string id(yytext);
               if (id.size() > 255) scanner_error("Identifier too long");
               yylval->emplace<std::string>(id);
               return token(ID);
            }


"=="   { return token(EQ); }
"<="   { return token(LEQ); }
">="   { return token(GEQ); }
"<>"   { return token(NEQ); }
"->"   { return token(ARROW); }
"||"   { return token(OR); }
"&&"   { return token(AND); }

"+"    { return token(PLUS); }
"-"    { return token(MINUS); }
"*"    { return token(TIMES); }
"/"    { return token(DIV); }
"%"    { return token(MOD); }
"="    { return token(EQUAL); }
"<"    { return token(LT); }
">"    { return token(GT); }

":"    { return token(COLON); }
";"    { return token(SEMI); }
","    { return token(COMMA); }
"."    { return token(DOT); }
"("    { return token(LP); }
")"    { return token(RP); }
"{"    { return token(LB); }
"}"    { return token(RB); }
"["    { return token(LSB); }
"]"    { return token(RSB); }
"#"    { return token(SHARP); }


.       { scanner_error(std::string("Illegal character: '") + yytext + "'"); }
        
%% 
int yyFlexLexer ::yylex () {return 0; } // DONT ERASE

%{
/* Lexical analyser */
#include "tree.h"
#include "tpcas.h"
#include "symbols.h"
#include <string.h>
int lineno;
int charno = 1;
%}


%option nounput
%option noinput
%x comm


%%COMMA

"void"                     { strcpy(yylval.type, "void"); charno += yyleng; return VOID; }
"if"                       { strcpy(yylval.type, yytext); charno += yyleng; return IF; }
"else"                     { strcpy(yylval.type, yytext); charno += yyleng; return ELSE; }
"while"                    { strcpy(yylval.type, yytext); charno += yyleng; return WHILE; }
"return"                   { strcpy(yylval.type, yytext); charno += yyleng; return RETURN; }
"int"                      { strcpy(yylval.type, yytext); charno += yyleng; return TYPE;  }
"char"                     { strcpy(yylval.type, yytext); charno += yyleng; return TYPE; }
"static"                   { strcpy(yylval.type, "static"); return STATIC; }

"="                        { charno++; return '='; }
"=="                       { strcpy(yylval.comp, yytext); charno += yyleng; return EQ; }
"!="                       { strcpy(yylval.comp, yytext); charno += yyleng; return EQ; }
"<"                        { strcpy(yylval.comp, yytext); charno++; return ORDER; }
">"                        { strcpy(yylval.comp, yytext); charno++; return ORDER; }
"<="                       { strcpy(yylval.comp, yytext); charno += yyleng; return ORDER; }
">="                       { strcpy(yylval.comp, yytext); charno += yyleng; return ORDER; }
[+-]                       { yylval.byte = yytext[0]; charno++; return ADDSUB; }
[*/%]                      { yylval.byte = yytext[0]; charno++; return DIVSTAR; }
"!"                        { charno++; return '!'; }

"&&"                       { strcpy(yylval.comp, yytext); charno += yyleng; return AND; }
"||"                       { strcpy(yylval.comp, yytext); charno += yyleng; return OR; }


";"                        { charno++; return ';'; }
","                        { charno++; return ','; }

"("                        { return '('; }
")"                        { return ')'; }
"{"                        { return '{'; }
"}"                        { return '}'; }

[ \t\r]+                     { charno += yyleng; }
\n 						   { yylineno++; charno = 1; }

[a-zA-Z_][a-zA-Z0-9_]*     { charno += yyleng; strcpy(yylval.ident, yytext); return IDENT; }
[0-9]+                     { yylval.num = atoi(yytext); return NUM; }
\'([^\'\\]|\\.)\'          { yylval.byte = yytext[1]; charno++; return CHARACTER; }


"/*" BEGIN comm ;
<comm>.|\n ;
<comm>"*/" BEGIN INITIAL ;
"//".*                     { ; }
.                          { return yytext[0]; }
%%
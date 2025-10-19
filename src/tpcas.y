%{
/* Parser */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "symbols.h"

int yylex(void);
void yyerror(const char *s);
Node *racine;
%}


%define parse.error verbose
%union {
    Node *node;
    char byte;
    int num;
    char ident[64];
    char type[6];
    char comp[3];
    char instruction[6];
}

%type <node> Prog DeclVars Declarateurs DeclStatic DeclFoncts DeclFonct EnTeteFonct Corps Parametres ListTypVar SuiteInstr Instr Exp Arguments TB FB M E T F ListExp
%token <type> TYPE VOID STATIC
%token <num> NUM
%token <comp> EQ OR AND ORDER
%token <byte> ADDSUB DIVSTAR CHARACTER EQUAL DIFFERENT
%token <ident> IDENT
%token <instruction> IF ELSE WHILE RETURN
%precedence NOELSE
%precedence ELSE

%%  
Prog:  DeclVars DeclFoncts { 
                             $$ = makeNode(Prog);
                             addChild($$, $1);
                             addChild($$, $2);
                             racine = $$;
                            }
    ;
DeclVars:
       DeclVars TYPE Declarateurs ';' { 
                                        
                                        if($1) {
                                          $$ = $1;
                                          Node * tmpType = makeNode(type);
                                          addSibling($1 , tmpType);
                                          strcpy(tmpType->type, $2);
                                          addChild(tmpType , $3);
                                        }
                                        else{
                                          Node * tmpType = makeNode(type);
                                          $$ = tmpType;
                                          strcpy(tmpType->type, $2);
                                          addChild(tmpType , $3);
                                        }
                                      }
    |                                 { $$ = NULL; }
    ;
DeclStatic:
       DeclStatic TYPE Declarateurs ';' {
                                        
                                          if($1) {
                                            $$ = $1;
                                            Node * tmpType = makeNode(type);
                                            strcpy(tmpType->type, $2);
                                            
                                            addSibling($$, tmpType);
                                            addChild(tmpType, $3); 
                                          } else {
                                            Node * tmpType = makeNode(type);
                                            $$ = tmpType;
                                            strcpy(tmpType->type, $2);
                                            addChild(tmpType, $3);
                                          }
                                         }
    |  DeclStatic STATIC TYPE Declarateurs ';' {

                                                if($1) {
                                                  $$ = $1;
                                                  Node * staticTmp = makeNode(STATIC);
                                                  Node * tmpType = makeNode(type);
                                                  strcpy(staticTmp->type, $2);
                                                  strcpy(tmpType->type, $3);
                                                  
                                                  addSibling($$, staticTmp);
                                                  addChild(staticTmp, tmpType);
                                                  addChild(tmpType, $4); 
                                                }else {
                                                  Node * staticTmp = makeNode(STATIC);
                                                  Node * tmpType = makeNode(type);
                                                  $$ = staticTmp;
                                                  strcpy(staticTmp->type, $2);
                                                  strcpy(tmpType->type, $3);
                                                  
                                                  addChild(staticTmp, tmpType);
                                                  addChild(tmpType, $4); 
                                                } 
                                               }
    |                                          { $$ = NULL;}
    ;
Declarateurs:
       Declarateurs ',' IDENT  { 
                                $$ = makeNode(Declarateurs);
                                Node * identTmp = makeNode(ident);
                                addSibling($$, $1); 
                                addChild($$, identTmp);
                                strcpy(identTmp->ident, $3);


                               }
    |  IDENT                   { 
                                $$ = makeNode(ident);
                                strcpy($$->ident, $1);
                               }
    ;
DeclFoncts:
       DeclFoncts DeclFonct   {
                                $$ = $1;
                                addSibling($$, $2);
                               }  
    |  DeclFonct              {
                                $$ = $1;
                              }
    ;
DeclFonct:                    
       EnTeteFonct Corps   {
                            $$ = makeNode(DeclFonct);
                            addChild($$, $1);
                            addChild($$, $2); 
                            }
    ;
EnTeteFonct:
       TYPE IDENT '(' Parametres ')' { 
                                      $$ = makeNode(EnTeteFonct);
                                      Node * typeTmp = makeNode(type);
                                      Node * identTmp = makeNode(ident);
                                      addChild($$, typeTmp);
                                  
                                      strcpy(typeTmp->type, $1);
                                      addChild(typeTmp, identTmp);
                                      strcpy(identTmp->ident, $2);
                                      addChild($$, $4);
                                      
                                    }
    |  VOID IDENT '(' Parametres ')' { 
                                      $$ = makeNode(EnTeteFonct);
                                      Node * typeTmp = makeNode(VOID);
                                      Node * identTmp = makeNode(ident);
                                      strcpy(typeTmp->type, $1);
                                      strcpy(identTmp->ident, $2);
                                      
                                      addChild($$, typeTmp);
                                      addChild(typeTmp, identTmp);
                                      addChild($$, $4);
                                      
                                    }
    ;
Parametres:
    VOID                            { 
                                    $$ = makeNode(Parametres);
                                    Node * voidTmp = makeNode(VOID);
                                    addChild($$, voidTmp);
                                    strcpy(voidTmp->type, $1);  
                                    }
    |  ListTypVar                   { 
                                    $$ = makeNode(Parametres);
                                    addChild($$, $1);
                                    }
    ;
ListTypVar:
       ListTypVar ',' TYPE IDENT    {
                                      
                                      if($1) {
                                        $$ = $1;
                                        Node * tmpType = makeNode(type);
                                        addSibling($1 , tmpType);
                                        strcpy(tmpType->type, $3);
                                        Node * tmpIdent = makeNode(ident);
                                        addChild(tmpType , tmpIdent);
                                        strcpy(tmpIdent->ident, $4);
                                        
                                      }
                                      else{
                                        Node * tmpType = makeNode(type);
                                        $$ = tmpType;
                                        strcpy($$->type, $3);
                                        Node * tmpIdent = makeNode(ident);
                                        addChild($$ , tmpIdent);
                                        strcpy(tmpIdent->ident, $4);
                                        
                                      }
                                      
                                     }
    |  TYPE IDENT                   {
                                      $$ = makeNode(type);
                                      strcpy($$->type, $1);  
                                      Node * tmpIdent = makeNode(ident);
                                      addChild($$ , tmpIdent);
                                      strcpy(tmpIdent->ident, $2);
                                      
                                    }
    ;
Corps: '{' DeclStatic SuiteInstr '}'   {
                                          $$ = makeNode(Corps);
                                          addChild($$, $2);
                                          addChild($$, $3);
                                        }
    ;
SuiteInstr:
       SuiteInstr Instr                 {
                                          if($1) {
                                            $$ = $1;
                                            addSibling($1 ,$2);
                                          }
                                          else{
                                            $$ = $2;
                                          }
                                        }
    |                                   { $$ = NULL;}
    ;
Instr:
       IDENT '=' Exp ';'                    { 
                                              $$ = makeNode(equal);
                                              Node * tmpIdent = makeNode(ident); 
                                              strcpy(tmpIdent->ident, $1);
                                              addChild($$, tmpIdent);
                                              addChild($$, $3);
                                            }
    |  IF '(' Exp ')' Instr %prec NOELSE    { 
                                              $$ = makeNode(IF); 
                                              strcpy($$->instruction, $1);
                                              addChild($$, $3);
                                              addChild($$, $5);
                                            }
    |  IF '(' Exp ')' Instr ELSE Instr      { 
                                              $$ = makeNode(IF);
                                              strcpy($$->instruction, $1);
                                              addChild($$, $3);
                                              addChild($$, $5);
                                              addChild($$, $7);
                                              
                                            }
    |  WHILE '(' Exp ')' Instr              {
                                              $$ = makeNode(WHILE);
                                              strcpy($$->instruction, $1);
                                              addChild($$, $3);
                                              addChild($$, $5);
                                            }
    |  IDENT '(' Arguments  ')' ';'         { 
                                              $$ = makeNode(AppelFonct);
                                              Node *tmp = makeNode(ident);
                                              strcpy(tmp->ident, $1);
                                      
                                              addChild($$,tmp);
                                              addChild($$, $3);
                                            }
    |  RETURN Exp ';'                       {
                                             $$ = makeNode(RETURN);  
                                             strcpy($$->instruction, $1);
                                             addChild($$, $2); 
                                            }
    |  RETURN ';'                           {
                                             $$ = makeNode(RETURN);  
                                             strcpy($$->instruction, $1);
                                            }
    |  '{' SuiteInstr '}'                   {
                                             $$ = $2;
                                            }
    |  ';'                                  { $$ = NULL; }
    ;
Exp :  Exp OR TB                            {
                                             $$ = makeNode(or);
                                             strcpy($$->comp, $2);
                                             addChild($$, $1);
                                             addChild($$, $3); 
                                            }
    |  TB                                   {
                                             $$ = $1;
                                            }
    ;
TB  :  TB AND FB                            {
                                             $$ = makeNode(and);
                                             strcpy($$->comp, $2);
                                             addChild($$, $1);
                                             addChild($$, $3);
                                            }
    |  FB                                   {
                                             $$ = $1;
                                            }
    ;
FB  :  FB EQ M                              {
                                             $$ = makeNode(eq);
                                             strcpy($$->comp, $2);
                                             addChild($$, $1);
                                             addChild($$, $3); 
                                            }
    |  M                                    {
                                             $$ = $1;
                                            }
    ;
M   :  M ORDER E                            {
                                             $$ = makeNode(order);
                                             strcpy($$->comp, $2);
                                             addChild($$, $1);
                                             addChild($$, $3);

                                            }
    |  E                                    {
                                             $$ = $1;  
                                            }
    ;
E   :  E ADDSUB T                           {
                                             $$ = makeNode(addsub);
                                             $$->byte = $2; 
                                             addChild($$, $1);
                                             addChild($$, $3); 
                                            }
    |  T                                    {
                                             $$ = $1;
                                            }
    ;    
T   :  T DIVSTAR F                          {
                                             $$ = makeNode(divstar);
                                             $$->byte = $2;
                                             addChild($$, $1);
                                             addChild($$, $3); 
                                            }
    |  F                                    {
                                             $$ = $1; 
                                            }
    ;
F   :  ADDSUB F                             { 
                                              $$ = makeNode(addsub);
                                              $$->byte = $1;
                                              addChild($$, $2);
                                            }
    |  '!' F                                {
                                              $$ = makeNode(different);
                                              addChild($$, $2);
                                            }
    |  '(' Exp ')'                          {
                                              $$ = $2;
                                            }
    |  NUM                                  { 
                                              $$ = makeNode(num);
                                              $$->num = $1; $$->flag_num = 1;
                                            }
    |  CHARACTER                            { 
                                              $$ = makeNode(character);
                                              $$->byte = $1;
                                            }
    |  IDENT                                { 
                                              $$ = makeNode(ident);
                                              strcpy($$->ident, $1); 

                                            }
    |  IDENT '(' Arguments  ')'             { 
                                              $$ = makeNode(AppelFonct);
                                              Node *tmp = makeNode(ident);
                                              strcpy(tmp->ident, $1);
                                      
                                              addChild($$,tmp);
                                              addChild($$, $3);
                                            }
    ;
Arguments:                                  
       ListExp                              {
                                              $$ = makeNode(Arguments);
                                              addChild($$, $1);
                                            }
    |                                       { $$ = NULL;}
    ;
ListExp:
       ListExp ',' Exp                      {
                                              if($1) {
                                                $$ = $1;
                                                addSibling($1 ,$3);
                                              }
                                              else{
                                                $$ = $3;
                                              }
                                            }
    |  Exp                                  {
                                              $$ = $1;
                                            }
    ;
%%

void yyerror(const char *s) {
    extern int yylineno;
    extern int charno;
    fprintf(stderr, "Erreur à la ligne %d : au caractère %d : %s \n", yylineno, charno, s);
}

void help() {
    printf("Ceci est une fenêtre d'aide, vous pouvez voir toutes les options implémentées\n");
    printf("Usage: ./bin/tpcas [OPTIONS] < [FICHIER.tpc]\n");
    printf("--tree, -t      affiche l’arbre du FICHIER.tpc\n");
    printf("--symb, -s      affiche la table des symboles\n");
    printf("--help, -h      affiche la fenêtre d’aide\n");
}

int main(int argc, char **argv) {
    int tree = 0;
    int symb = 0;
    int err_sem = 0;
  
    for(int i = 1; i < argc; i++) {
        if(strcmp(argv[i],"--tree") == 0 || strcmp(argv[i],"-t") == 0 ) {
            tree = 1;
        }
        if(strcmp(argv[i],"-h") == 0 || strcmp(argv[i],"--help") == 0) {
            help();
            return 0;
        }
        if(strcmp(argv[i],"-s") == 0 || strcmp(argv[i],"--symb") == 0) {
            symb = 1;
        }
    }

    FILE * fichier = fopen("_anonymous.asm", "w");
    if(!fichier) {
        fprintf(stderr, "lors de l'ouverture du fichier asm");
        return 3;
    }

    int res = yyparse();
    if(tree) {
        printTree(racine);
    }  
    
    TableSymbole table;  
    init_table(&table);   
    fill_table(&table, racine);
    if(test(&table, racine) == 2) err_sem = 1;
    if(verif_decl_types(&table, racine, -1) == 2) err_sem = 1;
    if(symb){
      affiche_table(&table);
    }
    free_table_symbole(&table);
    //generate_asm(racine, fichier);
    //deleteTree(racine);
    
    fclose(fichier);
     
    if(err_sem) 
      return 2;
    else 
      return res;
}
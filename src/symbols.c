#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "symbols.h"
#include "utils.h"
#include "verif_sem.h"


int adresse_courante = 0; // compteur pour mémoire statique
int type_de_retour_incorrecte = 0;
int verif_appel_error = 0;
int fonction_rvalue = 0;
int argument_correcte = 0;

/* Fonction pour initialiser la table des symboles */
void init_table(TableSymbole *table) {
  table->taille = 0;

  // getint() -> retourne int
  strcpy(table->symbols[table->taille].nom, "getint");
  table->symbols[table->taille].type = TYPE_INT;
  table->symbols[table->taille].est_function = 1;
  table->symbols[table->taille].globale = 0;
  table->symbols[table->taille].fonction_info = NULL;
  table->taille++;

  // getchar() -> retourne char
  strcpy(table->symbols[table->taille].nom, "getchar");
  table->symbols[table->taille].type = TYPE_CHAR;
  table->symbols[table->taille].est_function = 1;
  table->symbols[table->taille].globale = 0;
  table->symbols[table->taille].fonction_info = NULL;
  table->taille++;

  // putint(int) -> void
  strcpy(table->symbols[table->taille].nom, "putint");
  table->symbols[table->taille].type = TYPE_VOID;
  table->symbols[table->taille].est_function = 1;
  table->symbols[table->taille].globale = 0;
  FoncInfo *pi = malloc(sizeof(FoncInfo));
  strcpy(pi->nom, "n"); // nom du paramètre
  pi->type = TYPE_INT;
  pi->param = 1;
  pi->est_static = 0;
  pi->next = NULL;
  table->symbols[table->taille].fonction_info = pi;
  table->taille++;

  // putchar(char) -> void
  strcpy(table->symbols[table->taille].nom, "putchar");
  table->symbols[table->taille].type = TYPE_VOID;
  table->symbols[table->taille].est_function = 1;
  table->symbols[table->taille].globale = 0;
  FoncInfo *pc = malloc(sizeof(FoncInfo));
  strcpy(pc->nom, "c"); // nom du paramètre
  pc->type = TYPE_CHAR;
  pc->param = 1;
  pc->est_static = 0;
  pc->next = NULL;
  table->symbols[table->taille].fonction_info = pc;
  table->taille++;
}

/*Vérifie l'affectation d'une valeur à une fonction*/
void verif_affectation_fonction(TableSymbole *table, Node *corps, int function_index ) {
  for(Node *child = corps->firstChild; child != NULL; child = child->nextSibling){
    if(child->label == equal) {
 
      if(verif_decl_fonctions(table,FIRSTCHILD(child)->ident) != 0 && verif_nom_param(table,FIRSTCHILD(child)->ident,function_index) == 1 ) {
        
        fonction_rvalue = 2;
      }
      /*Verifier si le first child est une fonction et si il y pas de variable local de même nom*/
    }
    if(FIRSTCHILD(child)) {
      
      verif_affectation_fonction(table,FIRSTCHILD(child),function_index);
    }
  }
}

/*Verifie si l'appel de fonction a le même nom qu'une variable local ou parametre */
void verif_appel_fonction(TableSymbole *table, Node *corps, int function_index) {
  for(Node *child = corps->firstChild; child != NULL; child = child->nextSibling){
    if(child->label == AppelFonct) {
      verif_appel_error = check_appel_fonction(table,FIRSTCHILD(child)->ident,function_index); 
    }
    
    if(FIRSTCHILD(child)) {
        verif_appel_fonction(table,FIRSTCHILD(child),function_index);
    }
  }
}

/*Fonction qui verifie le type des arguments d'une fonction*/
void verif_tout_argument(TableSymbole *table, int *type_table,int nb_arguments, char* function_name) {
  int function_index = get_function_index(table,function_name);
  int compteur_comparaison = 0;
  if(function_index == -1) {
    fprintf(stderr,"Error : la fonction %s n'existe pas !\n",function_name);
    argument_correcte = 2;
    return;
  }
  for(FoncInfo *node = table->symbols[function_index].fonction_info; node != NULL; node = node->next) {
    if(nb_arguments > 0){
      if(node->param == 1 && (type_table[compteur_comparaison] != node->type)) {
        if(node->type == TYPE_VOID || type_table[compteur_comparaison] == TYPE_VOID ) {
          fprintf(stderr,"Error : void ne peux pas etre un argument de la fonction '%s'\n", function_name);
          exit(2);
        }
        fprintf(stderr,"Warning : les arguments ne sont pas de bon type\n");
      }
    }
    if(node->param == 1) {
      compteur_comparaison ++;
    }
  }
  printf("%d vs %d\n", compteur_comparaison, nb_arguments);

  if(compteur_comparaison != nb_arguments ) { // Il y a trop/pas assez d'arguments
    fprintf(stderr,"Erreur : l'appel de la fonction %s n'a pas le bon nombre d'arguments\n", function_name);
    argument_correcte = 2;
  }
 
}

void verif_argument_fonction_bis(TableSymbole *table, Node *child, int function_index) {
  if(SECONDCHILD(child)) { // Noeud Arguments
    int type[100] = {0};
    int compteur_argument = 0;
    
    for(Node *child2 = SECONDCHILD(child)->firstChild; child2 != NULL; child2 = child2->nextSibling){
      if(child2->label == AppelFonct){
        
        verif_argument_fonction_bis(table,child2,function_index);
        int called_index = get_function_index(table, FIRSTCHILD(child2)->ident);
        if (called_index == -1) {
          fprintf(stderr, "Erreur : fonction '%s' inconnue.\n", FIRSTCHILD(child2)->ident);
          type[compteur_argument++] = TYPE_VOID;
        } else {
          type[compteur_argument++] = table->symbols[called_index].type;
        }
        continue; 
      }
      if(child2->flag_num == 1 && child2->label != AppelFonct) {
        type[compteur_argument] = TYPE_INT;
        
      }
      if(child2->flag_num == 0 && strcmp(child2->ident, "") == 0 && child2->label != AppelFonct) {
       
        type[compteur_argument] = TYPE_CHAR;
      
      }
      if(strcmp(child2->ident, "") != 0 && child2->label != AppelFonct) {
  
        Type res_type = find_node_type(table,child2->ident,function_index);
        
        type[compteur_argument] = res_type;
        
      }
      compteur_argument ++;
    }
    for (int i = 0; i < compteur_argument; i++){
      printf("%d -> ", type[i]);
    }
    printf("\n");

    verif_tout_argument(table, type, compteur_argument, FIRSTCHILD(child)->ident);
  }
  if(!(SECONDCHILD(child))) {
    int type[100] = {0};
    
    verif_tout_argument(table,type, 0, FIRSTCHILD(child)->ident);
  }
}


/* Ajoute dans la table des symboles les informations d'une variable locale (ou paramètre) d'une fonction. */
void add_function_info(TableSymbole *table, Type type, int est_param, int est_static, char* nom, char* value, int function_index) {
  
  verif_param_varLocal_name(table, nom, function_index, est_param);

  FoncInfo *node = malloc(sizeof(FoncInfo));
  if (!node) {
    fprintf(stderr, "Erreur lors de la création du noeud.\n");
    exit(2);
  }

  strcpy(node->nom, nom);
  node->param = est_param;
  node->type = type;
  node->est_static = est_static;
  node->next = NULL;

  FoncInfo **head = &table->symbols[function_index].fonction_info;

  if (*head == NULL) {
    *head = node; // la liste était vide
  } else {
    FoncInfo *current = *head;
    while (current->next != NULL) {
      current = current->next;
    }
    current->next = node;
  }
}

/* Ajoute le symbole dans la table des symboles. */
void add_symbol(TableSymbole *table, char* var, Type type, int globale, int est_function) {
  verif_decl_global_name(table, var);
  if(est_function){
    verif_global_function_name(table,var);
  }
  if(table->taille > MAX_SYMBOLS) {
    fprintf(stderr, "Erreur ! Vous ne pouvez pas ajouter d'éléments !");
    exit(2);
  }

  if (strcmp(var, "getint") == 0 || strcmp(var, "getchar") == 0 ||
    strcmp(var, "putint") == 0 || strcmp(var, "putchar") == 0) {
    fprintf(stderr, "Erreur : Redéclaration d’une fonction (%s)\n", var);
    exit(2);
  }

  strcpy(table->symbols[table->taille].nom, var);
  table->symbols[table->taille].type = type;
  table->symbols[table->taille].globale = globale;
  table->symbols[table->taille].est_function = est_function;
  table->symbols[table->taille].fonction_info = NULL;
  table->taille ++;

  if(globale && !est_function) { // adresse pour les variables globales
    table->symbols[table->taille].adresse = adresse_courante;
    if(type == TYPE_INT) adresse_courante += 4;
    else adresse_courante ++;
  }
}

/* Parcours l'arbre abstrait et ajoute les informations des entêtes de fonctions dans la table des symboles  */
int parcours_EnTeteFonct(TableSymbole *table, Node * racine) {
  add_symbol(table, FIRSTCHILD(FIRSTCHILD(racine))->ident, get_type_from_node(FIRSTCHILD(racine)), 0, 1); // le nom et la signature de la fonction
  int function_index = get_function_index(table,FIRSTCHILD(FIRSTCHILD(racine))->ident);
  for (Node *child = racine->firstChild; child != NULL; child = child->nextSibling) {
    if(child->label == Parametres) {
      Node *p = child->firstChild;
      
      if (p->nextSibling == NULL && get_type_from_node(p) == TYPE_VOID) {
        continue;
      } else {
        
        // Cas général : on ajoute tous les paramètres
        for(Node *child2 = p; child2 != NULL; child2 = child2->nextSibling) {
          if(child2->label == type) {
            add_function_info(table,get_type_from_node(child2), 1,0,FIRSTCHILD(child2)->ident,NULL, function_index);
          }
        }
      }
    }
    
  }
  return function_index;
}

/* Parcours l'arbre abstrait et ajoute les informations des coprs de fonctions dans la table des symboles  */
void parcours_CorpsFonct(TableSymbole *table, Node *corps, int function_index) {
    for (Node *child = corps->firstChild; child != NULL; child = child->nextSibling) {
      if (child->label == type) {
        Type type_var = get_type_from_node(child);
        for (Node *node_decl = child->firstChild; node_decl != NULL; node_decl = node_decl->nextSibling) {
          if (node_decl->label == Declarateurs) {
            for (Node *sibling = node_decl->firstChild; sibling != NULL; sibling = sibling->nextSibling) {
              if (sibling->label == ident) {
                  add_function_info(table, type_var, 0, 0, sibling->ident, NULL, function_index);
              }
            }
          } else if (node_decl->label == ident) { // Déclaration simple
              add_function_info(table, type_var, 0, 0, node_decl->ident, NULL, function_index);
          }
        }
    }

    // Cas avec static
    if (child->label == 260) {
      Node *typeNode = FIRSTCHILD(child);
      if (typeNode && typeNode->label == type) {
        Type type_var = get_type_from_node(typeNode);

        for (Node *node_decl = typeNode->firstChild; node_decl != NULL; node_decl = node_decl->nextSibling) {
          if (node_decl->label == Declarateurs) {
            for (Node *sibling = node_decl->firstChild; sibling != NULL; sibling = sibling->nextSibling) {
              if (sibling->label == ident) {
                  add_function_info(table, type_var, 0, 1, sibling->ident, NULL, function_index);
              }
            }
          } else if (node_decl->label == ident) { // Déclaration simple
              add_function_info(table, type_var, 0, 1, node_decl->ident, NULL, function_index);
          }
        }
      }
    }
  }
}

/* Libère la mémoire des informations d'une fonction */
void free_fonction_info(FoncInfo *head) {
  while (head != NULL) {
      FoncInfo *temp = head;
      head = head->next;
      free(temp);
  }
}

/* Fonction pour libérer la mémoire de la table des symboles */
void free_table_symbole(TableSymbole *table) {
  for (int i = 0; i < table->taille; i++) {
      free_fonction_info(table->symbols[i].fonction_info);
      table->symbols[i].fonction_info = NULL; // Éviter les accès invalides
  }
  table->taille = 0; // Réinitialiser la table après libération
}

/* Affiche les informations d'une fonction */
void affiche_fonction_info(TableSymbole *table, int function_index) {
  
  if (function_index < 0 || function_index >= table->taille) {
      fprintf(stderr, "Erreur : index de fonction invalide (%d)\n", function_index);
      return;
  }

  FoncInfo *start = table->symbols[function_index].fonction_info;
  if (!start) {
      printf("Aucune variable associée à la fonction %s.\n", table->symbols[function_index].nom);
      return;
  }

  for (; start != NULL; start = start->next) {
    printf("\t%s %s ", start->nom, types[start->type]);
    if(start->param == 1) {
      printf("est un paramètre\n");
    } else {
      if(start->est_static == 1) {
        printf("est une variable statique\n");
      }else {
        printf("est une variable\n");
      }
    }
  }
  
}

/* Affiche la table des symboles des variables globales et des fonctions. */ 
void affiche_table(TableSymbole *table) {
  int global_var = 0;

  for (int i = 0; i < table->taille; i++) {
    if (table->symbols[i].est_function != 1) {
      global_var = 1;
      break;
    }
  }

  // Affichage des variables globales
  if (global_var) {
    printf("==== Table Variables Globales ====\n");
    for (int i = 0; i < table->taille; i++) {
      if (table->symbols[i].est_function != 1) {
        printf("[%d] ident : %s type : %s adresse : %d\n", i, table->symbols[i].nom, types[table->symbols[i].type], table->symbols[i].adresse);
      }
    }
  }

  // Affichage des fonctions
  for (int i = 0; i < table->taille; i++) {
    if (table->symbols[i].est_function == 1) {
      printf("\n==== Table fonction '%s' de type %s ====\n", table->symbols[i].nom, types[table->symbols[i].type]);
      affiche_fonction_info(table, i);
      printf("\n");
    }
  }
}

int collecte_arguments_types(Node *n, TableSymbole *table, int function_index, int *type, int index) {
    if (n == NULL) return index;

    // Cas 1 : Appel de fonction imbriqué
    if (n->label == AppelFonct) {
        int inner_index = get_function_index(table, FIRSTCHILD(n)->ident);
        type[index++] = table->symbols[inner_index].type;
        verif_argument_fonction_bis(table, n, inner_index);
        return index;
    }

    // Cas 2 : Constante entière
    if (n->flag_num == 1 && n->label != AppelFonct) {
        type[index++] = TYPE_INT;
        return index;
    }

    // Cas 3 : Caractère (entre apostrophes)
    if (n->flag_num == 0 && strcmp(n->ident, "") == 0 && n->label == character) {
        type[index++] = TYPE_CHAR;
        return index;
    }

    // Cas 4 : Identifiant (variable)
    if (strcmp(n->ident, "") != 0 && n->label != AppelFonct) {
        Type t = find_node_type(table, n->ident, function_index);
        type[index++] = t;
        return index;
    }

    if (n->label == addsub || n->label == divstar || n->label == equal || n->label == eq
      || n->label == and || n->label == or || n->label == different || n->label == order ) {
      Type t = get_expr_type(n, table, function_index);
      type[index++] = t;
      return index;
    }

    // Autre : opération arithmétique ou autre nœud avec enfants
    for (Node *child = n->firstChild; child != NULL; child = child->nextSibling) {
      index = collecte_arguments_types(child, table, function_index, type, index);
    }

    return index;
}

void verif_argument_fonction(TableSymbole *table, Node *corps, int function_index) {
  for(Node *child = corps->firstChild; child != NULL; child = child->nextSibling){
    if(child->label != AppelFonct) {
      verif_argument_fonction(table,child,function_index);
    }
    if(child->label == AppelFonct ) { // le 2eme fils du noued AppelFonct
      if(SECONDCHILD(child)) { // Noeud Arguments
        int type[100];
        int compteur_argument = collecte_arguments_types(SECONDCHILD(child), table, function_index, type, 0);
        
        verif_tout_argument(table, type, compteur_argument, FIRSTCHILD(child)->ident);

      }
      if(!(SECONDCHILD(child))) {
        int type[100];
        verif_tout_argument(table,type, 0, FIRSTCHILD(child)->ident);
      }
    }
  }
}
/*Fait la gestion de tout les types return*/
void parcours_arbre(TableSymbole *table, Node *corps, Type type_fonction, int function_index) {
  for (Node *child = corps->firstChild; child != NULL; child = child->nextSibling) {
    if (child->label == 275) { // si l'enfant est return
      Node *return_expression = FIRSTCHILD(child);

      if (type_fonction == TYPE_VOID && return_expression != NULL) {
        fprintf(stderr, "Erreur : la fonction %s est void pourtant elle retourne une valeur.\n", table->symbols[function_index].nom);
        type_de_retour_incorrecte = 2;
      }

      if (type_fonction != TYPE_VOID && return_expression == NULL) {
        fprintf(stderr, "Erreur : la fonction %s doit retourner une valeur mais retourne rien.\n", table->symbols[function_index].nom);
        type_de_retour_incorrecte = 2;
      }

      if (return_expression != NULL) {
        Type expr_type = get_expr_type(return_expression, table, function_index);

        if (expr_type == TYPE_VOID && type_fonction != TYPE_VOID) {
            fprintf(stderr, "Erreur : la fonction %s retourne une expression de type void !\n", table->symbols[function_index].nom);
            type_de_retour_incorrecte = 2;
        } else if (expr_type != type_fonction && expr_type != -1 && (expr_type == TYPE_VOID || type_fonction == TYPE_VOID)) {
            fprintf(stderr, "Erreur : la fonction %s retourne un type incompatible !\n", table->symbols[function_index].nom);
            type_de_retour_incorrecte = 2;
        } else if (expr_type != type_fonction && expr_type != -1 ) {
          fprintf(stderr, "Warning : la fonction %s retourne des types differents !\n", table->symbols[function_index].nom);
        }
    }
  }
  parcours_arbre(table, child, type_fonction, function_index);
  }
}

/* Remplit la table des symboles en parcourant l'arbre */
void fill_table(TableSymbole *table, Node *node) {
  int f_index = -1;
  if(node == NULL) {
    return;
  }
  switch (node->label)
  {
    case DeclFonct:
     
      f_index = parcours_EnTeteFonct(table,FIRSTCHILD(node));
      parcours_CorpsFonct(table,SECONDCHILD(node), f_index);
      parcours_arbre(table,SECONDCHILD(node),table->symbols[f_index].type,f_index);
      break;
    case type:
      if (FIRSTCHILD(node)->label == Declarateurs) {
        Node *current = FIRSTCHILD(node);
        while (current) {
          if (current->label == ident && strlen(current->ident) > 0) {
            add_symbol(table, current->ident, get_type_from_node(node), 1, 0);
          }
          if (current->label == Declarateurs) {
            Node *suite = FIRSTCHILD(current);
            while (suite) {
              if (suite->label == ident && strlen(suite->ident) > 0) {
                add_symbol(table, suite->ident, get_type_from_node(node), 1, 0);
              }
              suite = suite->nextSibling;
            }
            
          }
          current = current->nextSibling;
        }
      } else {
        // déclaration simple
        if (FIRSTCHILD(node)->label == ident && strlen(FIRSTCHILD(node)->ident) > 0) {
          add_symbol(table, FIRSTCHILD(node)->ident, get_type_from_node(node), 1, 0);
        }
      }
      break;
    default:
      break;
  }

  for (Node *child = node->firstChild; child != NULL; child = child->nextSibling) { 
    if(child->label == DeclFonct || child->label == type)
      fill_table(table,child);
  }
}

void test2(TableSymbole *table, Node *node) {
  int f_index = -1;
  if(node == NULL) {
    return;
  }
  if (node->label == DeclFonct){
    f_index = get_function_index(table,FIRSTCHILD(FIRSTCHILD(FIRSTCHILD(node)))->ident);
    verif_appel_fonction(table,SECONDCHILD(node),f_index);
    verif_affectation_fonction(table,SECONDCHILD(node),f_index);
    verif_argument_fonction(table,SECONDCHILD(node),f_index);
  }
  for (Node *child = node->firstChild; child != NULL; child = child->nextSibling) { 
    if(child->label == DeclFonct || child->label == type)
      test2(table,child);
  }
}

int test(TableSymbole *table, Node *node) {
  test2(table,node);
  if (argument_correcte == 2) { return 2;}
  if (type_de_retour_incorrecte == 2) {return 2;}
  return 0;
}


int verif_expression_rvalue(Node *parent, Node *node, TableSymbole *table, int index_fonct) {
  if (!node) return 0;

  // Vérifiaction expression de manière récursive
  if(node->flag_num == 1) {
    return 0;
  }
 
  if(node->flag_num == 0 && node->label == character && strcmp(node->ident, "") == 0) {
    return 0;
  }

  if(strcmp(node->ident, "") != 0 && parent->label != AppelFonct) {
    
    if(verif_variable_exist(table,node,index_fonct) == 1) {
      fprintf(stderr,"La variable à droite n'existe pas\n");
      exit(2);
    }
  }
  

  if(parent->label != AppelFonct) {
    if(strcmp(node->ident,"getint") == 0 || 
       strcmp(node->ident,"getchar") == 0||
       strcmp(node->ident,"putchar") == 0||
       strcmp(node->ident,"putint") == 0) {
        fprintf(stderr,"Error vous avez utilisé getint/getchar/putchar ou putint en tant que variable sans la declarer\n");
        return 2;
    }
  }

  if (node->label == AppelFonct) {

    Node *nom_fonc_node = node->firstChild;
    if (nom_fonc_node && nom_fonc_node->label == ident) {
      char *nom_fonc = nom_fonc_node->ident;
      
      int idx_fonct = get_function_index(table, nom_fonc);
      if (idx_fonct != -1 && table->symbols[idx_fonct].type == TYPE_VOID) {
        fprintf(stderr, "Erreur : appel à la fonction void '%s' dans une expression invalide (rvalue).\n", nom_fonc);
        return 2;
      }
    }
  }

  if(FIRSTCHILD(node)) {
    if (verif_expression_rvalue(node, FIRSTCHILD(node), table, index_fonct) != 0) return 2;
    if(SECONDCHILD(node)) {
      if (verif_expression_rvalue(node, SECONDCHILD(node), table, index_fonct) != 0) return 2;
    }
  }
  return 0; 
}


/*Cette fonction doit être utilisé uniquement sur un Node dont on est sur qu'il est "=" ou equal
Elle evalue la valeur de gauche pour savoir si elle est accepté ou non*/
int verif_expression_lvalue(TableSymbole *table, Node *node, int function_index) {
  if(!node) return 0;
  if(strcmp(FIRSTCHILD(node)->ident,"") == 0){
    fprintf(stderr,"La valeur de gauche doit forcement être une variable\n");
    exit(2);
  } 

  for(FoncInfo *info = table->symbols[function_index].fonction_info; info != NULL; info = info->next) {
    if(strcmp(FIRSTCHILD(node)->ident,info->nom) == 0) {return 0;} // On regarde les param et les variables locales
  }
  for (int i = 0; i < table->taille; i++){
    if(table->symbols[i].globale == 1 && strcmp(FIRSTCHILD(node)->ident,table->symbols[i].nom) == 0){ return 0;}//On regarde les valeurs globales
  }
  fprintf(stderr,"Vous avez pas declarer la valeur de gauche : %s\n",FIRSTCHILD(node)->ident);
  exit(2);
}

/* Vérifie la déclaration des identifiants utilisés et gèrent les erreurs de sémantiques. */
int verif_decl_types(TableSymbole *table, Node *node, int index_fonct) {
  if (!node) return 0;

  if (node->label == Prog && verif_main(table) != 0) {
      return 2;
  }

  if (node->label == DeclFonct) {
      Node *entete = FIRSTCHILD(node);
      char *nom_fonc = FIRSTCHILD(FIRSTCHILD(entete))->ident;
      int new_index_fonct = get_function_index(table, nom_fonc);

      if (new_index_fonct == -1) {
          fprintf(stderr, "Erreur : la fonction %s n'est pas déclarée.\n", nom_fonc);
          return 2;
      }

      if (verif_decl_types(table, node->firstChild, new_index_fonct) != 0) return 2;
      if (verif_decl_types(table, node->nextSibling, index_fonct) != 0) return 2;
      return 0;
  }

  if (node->label == ident && strlen(node->ident) > 0) {
      if (!est_declare(table, node->ident, index_fonct)) {
          fprintf(stderr, "Erreur : identifiant '%s' non déclaré.\n", node->ident);
          return 2;
      }
  }

  // Cas if/while (foo()) avec foo() -> void
  if (node->label == 272 || node->label == 274) {
    if(FIRSTCHILD(node) && FIRSTCHILD(node)->label == AppelFonct) {
      if(get_expr_type(FIRSTCHILD(node), table, index_fonct) == TYPE_VOID) {
        fprintf(stderr, "Erreur: Fonction %s retournant void dans une structure conditionnelle\n", FIRSTCHILD(FIRSTCHILD(node))->ident);
        return 2;
      }
    }
  }

  // Affectation : x = y;
  if (node->label == equal && FIRSTCHILD(node)->label == ident && SECONDCHILD(node)->label == ident) {
      char *gauche = FIRSTCHILD(node)->ident;
      char *droite = SECONDCHILD(node)->ident;

      Type type_gauche = type_ident(table, gauche, index_fonct);
      Type type_droite = type_ident(table, droite, index_fonct);

      if (type_gauche == TYPE_CHAR && type_droite == TYPE_INT) {
          printf("Warning : affectation d'un int vers un char (%s = %s).\n", gauche, droite);
          // Pas d'erreur bloquante ici
      }
  }

  // Opérateurs binaires avec AppelFonct
  if (node->label == different || node->label == addsub || node->label == order || node->label == divstar || node->label == or || node->label == and) {
      Node *child = FIRSTCHILD(node);
      if (child && child->label == AppelFonct) {
          char *nom_fonct = FIRSTCHILD(child)->ident;
          int idx = get_function_index(table, nom_fonct);
          if (idx != -1 && table->symbols[idx].type == TYPE_VOID) {
              fprintf(stderr, "Erreur : opérateur appliqué à fonction void '%s'.\n", nom_fonct);
              return 2;
          }
      }
  }

  // Vérification de lvalue
  if(node->label == equal) {
    verif_expression_lvalue(table, node, index_fonct);
  }

  // Vérification rvalue
  if (node->label == addsub || node->label == divstar ||
      node->label == order || node->label == different || node->label == equal ||
      node->label == or || node->label == and) {
      if (verif_expression_rvalue(node,node, table, index_fonct) != 0)
          return 2;
  }


  // Affectation : x = f()
  if (node->label == equal && FIRSTCHILD(node)->label == ident && SECONDCHILD(node)->label == AppelFonct) {
      Node *appel = SECONDCHILD(node);
      if (!appel || appel->firstChild == NULL) {
          fprintf(stderr, "Erreur : appel de fonction mal formé.\n");
          return 2;
      }

      char *nom_fonc = FIRSTCHILD(appel)->ident;
      int idx = get_function_index(table, nom_fonc);

      if (idx == -1) {
          fprintf(stderr, "Erreur : fonction '%s' non déclarée.\n", nom_fonc);
          return 2;
      }

      if (table->symbols[idx].type == TYPE_VOID) {
          fprintf(stderr, "Erreur : affectation depuis une fonction void '%s'.\n", nom_fonc);
          return 2;
      }

      // Vérification des arguments
      Node *args = FIRSTCHILD(appel)->nextSibling;
      int nb_args = 0;
      for (Node *n = args ? args->firstChild : NULL; n; n = n->nextSibling) nb_args++;

      FoncInfo *info = table->symbols[idx].fonction_info;
      int nb_params = 0;
      while (info != NULL) {
        nb_params++;
        info = info->next;
    }

      Node *arg_node = args ? args->firstChild : NULL;
      for (FoncInfo *i = info; i && arg_node; i = i->next, arg_node = arg_node->nextSibling) {
          Type t = get_expr_type(arg_node, table, index_fonct);
          if (t == -1) {
              fprintf(stderr, "Erreur : expression invalide dans appel à %s.\n", nom_fonc);
              return 2;
          }
          if (t != i->type) {
              fprintf(stderr, "Erreur : type incorrect pour l'argument %s dans l'appel à %s.\n", i->nom, nom_fonc);
              return 2;
          }
      }
  }

  // Appel de fonction simple
  if (node->label == AppelFonct) {
      Node *nom_node = node->firstChild;
      if (!nom_node || nom_node->label != ident) {
          fprintf(stderr, "Erreur : appel de fonction mal formé.\n");
          return 2;
      }

      char *nom_fonct = nom_node->ident;

      if (est_declare_local(table, nom_fonct, index_fonct)) {
          printf("Warning : '%s' masque une fonction globale.\n", nom_fonct);
          exit(2);
      }

      int idx = get_function_index(table, nom_fonct);
      if (idx == -1) {
          fprintf(stderr, "Erreur : '%s' n'est pas une fonction.\n", nom_fonct);
          exit(2);
      }
  }

  // Return dans fonction void avec une valeur
  if (node->label == 275) { 
      if (table->symbols[index_fonct].type == TYPE_VOID && node->firstChild != NULL) {
          fprintf(stderr, "Erreur : return avec valeur dans fonction void '%s'.\n", table->symbols[index_fonct].nom);
          return 2;
      }
  }

  // Appels récursifs
  if (verif_decl_types(table, node->firstChild, index_fonct) != 0) return 2;
  if (verif_decl_types(table, node->nextSibling, index_fonct) != 0) return 2;

  return 0;
}

//=================================================================NASM===============================================================
/* Génère de l’assembleur NASM dans le fichier _anonymous.asm en gérant les différents cas*/
void generate_asm(Node *node, FILE *fichier) {
    if (!node) return;

    if (node->label == DeclFonct) {
        Node *entete = FIRSTCHILD(node);      
        Node *type_fonct = FIRSTCHILD(entete);     
        Node *ident_fonct = FIRSTCHILD(type_fonct);   

        if (strcmp(ident_fonct->ident, "main") == 0) {
            fprintf(fichier,
                "global _start\n"
                "section .data\n"
                "result db 0\n"
                "section .text\n"
                "_start:\n"
            );
            Node *corps = SECONDCHILD(node);
            generate_asm(corps, fichier);
            fprintf(fichier,
                "    pop rax\n" // Gérer ce cas 
                "    add rax, '0'\n"
                "    mov [result], al\n"
                "    mov rax, 1\n"
                "    mov rdi, 1\n"
                "    mov rsi, result\n"
                "    mov rdx, 1\n"
                "    syscall\n"
                "    mov rax, 60\n"
                "    xor rdi, rdi\n"
                "    syscall\n"
            );
            return;
        }
    }
    else if (node->label == addsub) {
        Node *left = FIRSTCHILD(node);
        Node *right = SECONDCHILD(node);

        if (left->label == num && right->label == num) {
            fprintf(fichier,
                "    ; %d - %d\n"
                "    push %d\n"
                "    push %d\n"
                "    pop rbx\n"
                "    pop rax\n"
                "    sub rax, rbx\n"
                "    push rax\n",
                left->num, right->num,
                left->num, right->num
            );
        }
        return; // Éviter de repasser dans ce cas lors des appels récursifs
    }

    generate_asm(node->firstChild, fichier);
    generate_asm(node->nextSibling, fichier);
}
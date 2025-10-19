#include "utils.h"
#include <string.h> 

/* Cherche les instructions return et return le type retourné */
Type find_node_type(TableSymbole *table ,char* ident, int function_index){
  for(int i = 0; table->taille > i; i++ ){
    if(strcmp(table->symbols[i].nom, ident) == 0 && table->symbols[i].globale) {
      return table->symbols[i].type;
    }
  }
  for(FoncInfo *node = table->symbols[function_index].fonction_info; node != NULL; node = node->next) {
    if(strcmp(node->nom,ident) == 0) {
      return node->type;
    }
  }
  return TYPE_VOID;
  
}

/* Retourne l'indice de la fonction dans la tables des symboles à partir de son nom. */
int get_function_index(TableSymbole *table, char *nom) {
  if(!nom) {
    return -1;
  }
  for(int i = 0; table->taille > i ;i++) {
    if(strcmp(table->symbols[i].nom,nom) == 0 && table->symbols[i].est_function == 1) {
      return i;
    }
  }
  return -1;
}

/* Retourne le type du noeud passé en paramètre. La fonction retourne -1 si le type est inconnu */
int get_type_from_node(Node *node) {
    char *node_type = node->type;
    if(strcmp(node_type,"int") == 0) {
      return TYPE_INT;
    }
    if(strcmp(node_type,"char") == 0) {
      return TYPE_CHAR;
    }
    if(strcmp(node_type,"void") == 0) {
      return TYPE_VOID;
    }
    return -1;
}

/* Vérifie si les identifiants ont été déclaré et ajouté dans la table de symboles. */
int est_declare(TableSymbole * table, char * nom, int fonction_index) {
  if (fonction_index != -1) {

    FoncInfo * infos = table->symbols[fonction_index].fonction_info;
    while (infos != NULL) {
      if (strcmp(infos->nom, nom) == 0)
        return 1;
      infos = infos->next;
    }
  }

  for (int i = 0; i < table->taille; i++){
  
    if (strcmp(table->symbols[i].nom, nom) == 0) {
      
      return 1;
    }
  }
  return 0; // pas bon
}


/* Retourne le type des informations de la table des symboles */
Type type_ident(TableSymbole *table, char *nom, int fonction_index) {
  if (fonction_index != -1) {
    FoncInfo *infos = table->symbols[fonction_index].fonction_info;
    while (infos != NULL) {
      if (strcmp(infos->nom, nom) == 0)
        return infos->type;
      infos = infos->next;
    }
  }

  for (int i = 0; i < table->taille; i++) {
    if (strcmp(table->symbols[i].nom, nom) == 0) {
      return table->symbols[i].type;
    }
  }

  return -1;
}

Type get_expr_type(Node *node, TableSymbole *table, int index_fonct) {
  if(!node) return -1;

  switch(node->label) {
    case num:
      return TYPE_INT;
    case ident:
      return type_ident(table, node->ident, index_fonct);
    case addsub:
    case divstar: {
      Node *left = FIRSTCHILD(node);
      Node *right = SECONDCHILD(node);
  
      if (!left) return -1;
  
      Type left_type = get_expr_type(left, table, index_fonct);
      if (right == NULL) {
          // Cas du moins unaire : -x
          if (left_type != TYPE_INT) return -1;
          return TYPE_INT;
      }
  
      // Cas binaire : x - y
      Type right_type = get_expr_type(right, table, index_fonct);
      if (left_type != TYPE_INT || right_type != TYPE_INT) return -1;
      return TYPE_INT;
    }
    case AppelFonct: {
      int index_fonct_type = get_function_index(table, FIRSTCHILD(node)->ident);
      if (index_fonct_type != -1)
        return table->symbols[index_fonct_type].type;
      return -1;
    }
      
    default:
      return -1;
  }
}


int est_declare_local(TableSymbole *table, char *nom, int fonction_index) {
  if (fonction_index != -1) {
      FoncInfo *infos = table->symbols[fonction_index].fonction_info;
      while (infos != NULL) {
          if (strcmp(infos->nom, nom) == 0) {
              return 1;
          }
          infos = infos->next;
      }
  }
  return 0; 
}
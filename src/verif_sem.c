#include "verif_sem.h"
#include "tree.h"
#include <string.h> 
#include <stdlib.h>


/* Vérifie la redeclaration d'une variable globale */
int verif_decl_global_name(TableSymbole *table, char* nom_a_verif) {
  for(int i = 0; i < table->taille; i ++) {
    if(table->symbols[i].globale) {
      if(strcmp(table->symbols[i].nom,nom_a_verif) == 0){
        fprintf(stderr,"Vous ne pouvez pas redeclarer une variable global\n");
        exit(2);
      }
    }
    
  }
  return 0;
}

int verif_decl_fonctions(TableSymbole *table, char *function_name) {
  for(int i = 0; i < table->taille; i++) {
    if(strcmp(table->symbols[i].nom, function_name) == 0 && table->symbols[i].est_function == 1) { // on regarde si la fonction est declare
      return 0; // la fonction est declaré 0 probleme
    }
  }
  return 1;
}

int verif_nom_param(TableSymbole *table, char *function_name, int function_index){
  for(FoncInfo *node = table->symbols[function_index].fonction_info; node != NULL; node = node->next) {
    if(strcmp(node->nom,function_name) == 0){ // on cherche une varaible parametre ou local qui a le nom de la fonction
      return 0; // le nom est juste le même qu'une autre fonction 
    }
  }
  return 1; // il y a pas de param ou de variable local avec le nom function_name
}

/* Vérifie si une variable globale et une fonction possèdent un nom identique. Si oui, la fonction renvoie un message d'erreur. */
int verif_global_function_name(TableSymbole *table, char* nom_a_verif) {
  for(int i = 0; i < table->taille; i ++) {
    if(table->symbols[i].est_function == 0 && strcmp(table->symbols[i].nom, nom_a_verif) == 0){
      fprintf(stderr,"Vous ne pouvez pas declarer le même nom pour une variable global et une fonction\n");
      exit(2);
    }
    if(table->symbols[i].est_function == 1 && strcmp(table->symbols[i].nom, nom_a_verif) == 0){
      fprintf(stderr,"Vous ne pouvez pas declarer le même nom pour une 2 fonctions\n");
      exit(2);
    }

  }
  return 0; 
}

/* Vérifie si les paramètres n'ont pas le même nom que les variables locales */
int verif_param_varLocal_name(TableSymbole *table, char *nom_a_verif, int function_index, int est_param) {
  for(FoncInfo *node = table->symbols[function_index].fonction_info; node != NULL; node = node->next) {
    if(strcmp(node->nom, nom_a_verif) == 0) {
      if (node->param == est_param) {
          fprintf(stderr, "Erreur : nom '%s' déjà utilisé comme %s dans la fonction.\n", nom_a_verif, est_param ? "paramètre" : "variable");
      } else {
          fprintf(stderr, "Erreur : nom '%s' utilisé à la fois comme paramètre et variable dans la fonction.\n", nom_a_verif);
      }
      exit(2);
    }
  }
  return 0;
}

int check_appel_fonction(TableSymbole *table,char *nom, int function_index) {
  for(FoncInfo *node = table->symbols[function_index].fonction_info; node != NULL; node = node->next) {
    if(strcmp(nom,node->nom) == 0) {
      return 2;
    }
  }
  return 0;
}

/* Vérifie la présence d’une fonction main de type int. */
int verif_main(TableSymbole *table) {
  for (int i = 0; i < table->taille; i++) {
    if(strcmp(table->symbols[i].nom,"main") == 0 && table->symbols[i].est_function == 1 && table->symbols[i].type == TYPE_INT) {
      return 0;
    }
    
    if(strcmp(table->symbols[i].nom,"main") == 0 && table->symbols[i].est_function == 1) {
      return 2; // Warning
    }
    
  }
  fprintf(stderr,"Erreur : Il n'y pas de main dans le fichier\n");
  return 2;
}

int verif_variable_exist(TableSymbole *table,Node *node, int function_index) {
  if(!node) {return 1;}
  for(FoncInfo *info = table->symbols[function_index].fonction_info; info != NULL; info = info->next) {
    if(strcmp(node->ident,info->nom) == 0) {return 0;} // On regarde les param et les variables locales
  }
  for (int i = 0; i < table->taille; i++){
    if(table->symbols[i].globale == 1 && strcmp(node->ident,table->symbols[i].nom) == 0){ return 0;}//On regarde les valeurs globales
  }
  return 1;
}

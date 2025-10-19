#ifndef VERIFS_H
#define VERIFS_H
#include "symbols.h"  // pour TableSymbole, etc.

int verif_decl_global_name(TableSymbole *table, char* nom_a_verif);

int verif_decl_fonctions(TableSymbole *table, char *function_name);

int verif_nom_param(TableSymbole *table, char *function_name, int function_index);

int verif_global_function_name(TableSymbole *table, char* nom_a_verif);

int verif_param_varLocal_name(TableSymbole *table, char *nom_a_verif, int function_index, int est_param);

int check_appel_fonction(TableSymbole *table,char *nom, int function_index);

int verif_main(TableSymbole *table);

int verif_variable_exist(TableSymbole *table, Node *node, int function_index);

#endif
#ifndef UTILS_H
#define UTILS_H

#include "symbols.h"  // pour TableSymbole, etc.
#include "tree.h"     // pour Node

Type find_node_type(TableSymbole *table ,char* ident, int function_index);

int get_function_index(TableSymbole *table, char *nom);

int get_type_from_node(Node *node);

int est_declare_local(TableSymbole *table, char *nom, int fonction_index);

int est_declare(TableSymbole * table, char * nom, int fonction_index);

Type type_ident(TableSymbole *table, char *nom, int fonction_index);

Type get_expr_type(Node *node, TableSymbole *table, int index_fonct);

#endif

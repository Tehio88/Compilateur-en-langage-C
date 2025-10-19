#ifndef SYMB_H
#define SYMB_H

#include <stdio.h>
#define MAX_SYMBOLS 1000

typedef struct Node Node;

typedef enum {
    TYPE_VOID,
    TYPE_INT,
    TYPE_CHAR
} Type;

static const char * const types[] = {
	[TYPE_VOID] = "VOID",
	[TYPE_INT] = "INT",
	[TYPE_CHAR] = "CHAR"
};

// Structure pour stocker une variable de fonction (liste chaînée)
typedef struct FoncInfo {
    char nom[64];           // Nom de la variable
    char value[64];         // Valeur de la variable
    Type type;               // Type de la variable
    int param;               // 1 si c'est un paramètre, 0 sinon
    int est_static;          // 1 si la variable est static, 0 sinon
    struct FoncInfo *next;   // Pointeur vers le prochain élément
} FoncInfo;
    

// Structure pour représenter un symbole
typedef struct {
    char nom[64];               // Nom du symbole
    Type type;               // Type du symbole
    int globale;             // 1 si global, 0 si local
    int est_function;        // 1 si c'est une fonction, 0 sinon
    FoncInfo *fonction_info; // Tableau d'informations sur la fonction
    int adresse; // Adresse memoire statique
} Symbol;

// Structure pour la table des symboles
typedef struct {
    Symbol symbols[MAX_SYMBOLS];  // Tableau de symboles
    int taille;                   // Taille actuelle de la table
} TableSymbole;

// Fonction pour initialiser la table des symboles
void init_table(TableSymbole *table);

// Fonction pour remplir la table des symboles à partir d'un arbre
void fill_table(TableSymbole *table, Node *node);

// Fonction pour afficher la table des symboles
void affiche_table(TableSymbole *table);

// Fonction pour libérer la mémoire de la table des symboles
void free_table_symbole(TableSymbole *table);

// Vérifie la déclaration des identifiants utilisés et gèrent les erreurs de sémantiques
int verif_decl_types(TableSymbole *table, Node *node, int index_fonct);

// test
int test(TableSymbole *table, Node *node);

// Génère de l’assembleur NASM dans le fichier _anonymous.asm en gérant les différents cas
void generate_asm(Node *node, FILE *fichier);

#endif

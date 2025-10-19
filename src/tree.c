/* tree.c */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
extern int lineno;       /* from lexer */

static const char *StringFromLabel[] = {
  "Prog",
  "DeclVars",
  "DeclFoncts",
  "Declarateurs",
  "DeclStatic",
  "DeclFonct", 
  "EnTeteFonct", 
  "Corps", 
  "Parametres", 
  "ListTypVar", 
  "SuiteInstr",
  "Instr", 
  "Exp", 
  "Arguments", 
  "TB",
  "FB", 
  "M", 
  "E", 
  "T", 
  "F", 
  "ListExp",
  "type",
  "num",
  "eq",
  "or",
  "and", 
  "order",
  "addsub",
  "divstar",
  "character",
  "ident",
  "Void",
  "Static",
  "equal",
  "different",
  "AppelFonct"
  /* list all other node labels, if any */
  /* The list must coincide with the label_t enum in tree.h */
  /* To avoid listing them twice, see https://stackoverflow.com/a/10966395 */
};

Node *makeNode(label_t label) {
  Node *node = malloc(sizeof(Node));
  if (!node) {
    printf("Run out of memory\n");
    exit(1);
  }
  *node = (Node){0};
  node->label = label;
  node-> firstChild = node->nextSibling = NULL;
  node->lineno = lineno;

  return node;
}

void addSibling(Node *node, Node *sibling) {
  if(!node) return;

  Node *curr = node;
  while (curr->nextSibling != NULL) {
    curr = curr->nextSibling;
  }
  curr->nextSibling = sibling;
}

void addChild(Node *parent, Node *child) {
  if(!parent || !child) return;

  if (parent->firstChild == NULL) {
    parent->firstChild = child;
  }
  else {
    addSibling(parent->firstChild, child);
  }
}

void deleteTree(Node *node) {
  if (node->firstChild) {
    deleteTree(node->firstChild);
  }
  if (node->nextSibling) {
    deleteTree(node->nextSibling);
  }
  free(node);
}

void printTree(Node *node) {
  static bool rightmost[128]; // tells if node is rightmost sibling
  static int depth = 0;       // depth of current node
  for (int i = 1; i < depth; i++) { // 2502 = vertical line
    printf(rightmost[i] ? "    " : "\u2502   ");
  }
  if (depth > 0) { // 2514 = L form; 2500 = horizontal line; 251c = vertical line and right horiz 
    printf(rightmost[depth] ? "\u2514\u2500\u2500 " : "\u251c\u2500\u2500 ");
  }
  
  if(node->flag_num == 1) {
    printf("%d", node->num);
  } else if(node->byte != '\0'){
    if(node->label == 29)
      printf("'%c'", node->byte);
    else 
      printf("%c", node->byte);
  } else if(node->comp[0] != '\0') {
    printf("%s", node->comp);
  } else if(node->ident[0] != '\0') {
    if (node->label == AppelFonct) {
      printf("AppelFonct: %s", node->ident);
    } else {
      printf("%s", node->ident);
    }
  } else if(node->type[0] != '\0') {
    printf("%s", node->type);
  } else if(node->instruction[0] != '\0') {
    printf("%s", node->instruction);
  } else if(node->label == 33) {
    printf("=");
  } else if(node->label == 34) {
    printf("!");
  } else
    printf("%s", StringFromLabel[node->label]);

  printf("\n");
  depth++;
  for (Node *child = node->firstChild; child != NULL; child = child->nextSibling) {
    rightmost[depth] = (child->nextSibling) ? false : true;
    printTree(child);
  }
  depth--;
}

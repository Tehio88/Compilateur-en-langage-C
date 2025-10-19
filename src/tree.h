/* tree.h */

typedef enum {
  Prog,
  DeclVars,
  DeclFoncts,
  Declarateurs,
  DeclStatic,
  DeclFonct, 
  EnTeteFonct, 
  Corps, 
  Parametres, 
  ListTypVar, 
  SuiteInstr,
  Instr, 
  Exp, 
  Arguments, 
  TB,
  FB, 
  M, 
  E, 
  T, 
  F, 
  ListExp,
  type,
  num,
  eq,
  or,
  and, 
  order,
  addsub,
  divstar,
  character,
  ident,
  Void, 
  Static,
  equal,
  different,
  AppelFonct
  /* list all other node labels, if any */
  /* The list must coincide with the string array in tree.c */
  /* To avoid listing them twice, see https://stackoverflow.com/a/10966395 */
} label_t;

typedef struct Node {
  label_t label;
  struct Node *firstChild, *nextSibling;
  int lineno;

  char byte;
  int num;
  int flag_num;
  char ident[64];
  char type[6];
  char comp[3];
  char instruction[6];

} Node;

Node *makeNode(label_t label);
void addSibling(Node *node, Node *sibling);
void addChild(Node *parent, Node *child);
void deleteTree(Node*node);
void printTree(Node *node);

#define FIRSTCHILD(node) node->firstChild
#define SECONDCHILD(node) node->firstChild->nextSibling
#define THIRDCHILD(node) node->firstChild->nextSibling->nextSibling
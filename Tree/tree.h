#ifndef TREE_H    
#define TREE_H 
#include <stdio.h> // 🤓🤓🤓🤓🤓🤓🤓🤓🤓 - мой ментор
#include <malloc.h>
#include <math.h>
#include <stdlib.h> 
#include <assert.h>
#include <string.h>

typedef enum
{
    NOERROR = 0,
    POISONERR,
    SAMEKIDS,
    LEFTADOPTED,
    RIGHTADOPTED,
    CYCLEORSMTH,
    TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID,
    WHO_ARE_YOU_GIVING_BIRTH_TO,
    POISONED_PARENT
} ERRTREE;

typedef struct 
{
    ERRTREE errenum;
    const char *message;
} ERRTREESTRUCT;

typedef struct
{
    int val;
} Node_data;

typedef struct _Node
{
    Node_data data;
    _Node *Parent;
    _Node *LeftKid;
    _Node *RightKid;
} Node;

typedef struct 
{
    Node *root; 
    size_t size;
} Tree;

typedef enum
{
    left,
    right

} LeftOrRight;

const int NormLogWidth = 400;

const int PoisonVal = 666666;

ERRTREE TreeInit(Tree *tree, Node *root, Node_data data, FILE* htmfile, long unsigned line);
ERRTREE GiveBirth(Tree *tree, Node *parent, Node* child, LeftOrRight LOR, Node_data kiddata, FILE* htmfile, long unsigned line);
void NodeInit(Node* parent, Node *node, Node_data data);

void NodeDestroy(Node *parent, Node *node);
ERRTREE TreeDestroy(Tree *tree, Node *root, FILE* htmfile, Node *parent = NULL, long unsigned line = 0);
void KillTheEntireFamily(Tree *tree, FILE *htmfile, long unsigned line);

void TreeReallocIfNeeded(Tree *tree);

void NodeVerify(Node *node, ERRTREE *err, FILE *htmfile, long unsigned line);
void TreeVerify(Node* root, size_t size, ERRTREE *err, FILE *htmfile,  long unsigned line, bool UpdateNodesCounter);
void CheckVal(double val, ERRTREE *err);
void CheckKids(Node *Left, Node *Right, ERRTREE *err);
void CheckLeftAdopted(Node *kid, Node *node, ERRTREE *err);
void CheckRightAdopted(Node *kid, Node *node, ERRTREE *err);
void CheckNodesCounter(size_t counter, size_t size, ERRTREE *err);

void PrintError(ERRTREE err, FILE * htmfile, long unsigned line);

void NodeDotDump(Node *node, FILE *dotfile);
void TreeDotDump(Node *root, FILE *dotfile);
void TreeSvgDump(Tree *tree, const char *filename);
void DrawHeader(FILE *dotfile);
void DrawNode(FILE *dotfile, Node *node);
void DrawEdge(FILE *dotfile, Node *node1, Node *node2);

ERRTREE TreeLogWrite(FILE* htmfile, Tree *tree, int LogWidth, unsigned long line);
ERRTREE TreeLog(FILE *htmfile, Tree *tree, int LogWidth, const char *DumpFileName, long unsigned line);
void LogHeader(FILE *htmfile);
void LogEnd(FILE *htmfile, long unsigned line);

void ExportTree(Node *root, FILE *stream);

#endif 
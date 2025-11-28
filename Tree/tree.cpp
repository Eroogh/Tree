#include "tree.h"

// FUCKING MORON YOU IMBECILE 

const ERRTREESTRUCT ErrorMessages[] =
{
    {POISONERR,    "THERE'S POISON IN NODE"},
    {SAMEKIDS,     "LEFT KID'S POINTER EQUALS TO THE RIGHT KID'S ONE"},
    {LEFTADOPTED,  "LEFT KID IS ADOPTED (NO ONE POINTING TO THE LEFT KID)"},
    {LEFTADOPTED,  "RIGHT KID IS ADOPTED (NO ONE POINTING TO THE RIGHT KID)"},
    {CYCLEORSMTH,  "THERE'S A CYCLE IN TREE OR OTHER PROBLEM"},
    {TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID, "ABORT!!! YOU ARE TRYING TO GIVE A BIRTH TO ALREADY EXISTING KID"},
    {POISONED_PARENT, "ABORT!!! PARENT IS FUCKED UP CALL CUSTODY ASAP!!!"}
};

ERRTREE TreeInit(Tree *tree, Node *root, Node_data data, FILE* htmfile, long unsigned line)
{
    assert(tree);
    assert(htmfile);

    (tree->root) = root;
    root->data = data;
    root->LeftKid  = NULL;
    root->RightKid = NULL;
    tree->size = 1;

    LogHeader(htmfile);

    return TreeLogWrite(htmfile, tree, NormLogWidth, line);
}

void KillTheEntireFamily(Tree *tree, FILE *htmfile, long unsigned line)
{
    assert(tree);
    assert(tree->root);
    assert(htmfile);

    TreeDestroy(tree, (tree->root), htmfile, NULL, line);

    LogEnd(htmfile, line);
}

ERRTREE TreeDestroy(Tree *tree, Node *root, FILE* htmfile, Node *parent, long unsigned line)
{
    assert(root);
    assert(htmfile);

    if (root->LeftKid != NULL && ((root->LeftKid)->data).val != PoisonVal)
        TreeDestroy(tree, root->LeftKid, htmfile, root, line);

    if (root->RightKid != NULL && ((root->RightKid)->data).val != PoisonVal)
        TreeDestroy(tree, root->RightKid, htmfile, root, line);

    fprintf(htmfile, "\t<p>\nDestroying Node - %d</p>\n", root->data.val);
    NodeDestroy(parent, root);

    return TreeLogWrite(htmfile, tree, NormLogWidth, line);
}

void NodeDestroy(Node *parent, Node *node)
{
    assert(node);
    if (parent != NULL)
    {
        if (parent->LeftKid == node)
            parent->LeftKid = NULL;
        if (parent->RightKid == node)
            parent->RightKid = NULL;
    }

    (node->data).val = PoisonVal;
    (node->LeftKid) = NULL;
    (node->RightKid) = NULL;
}

void NodeInit(Node* parent, Node *node, Node_data data)
{
    assert(node);
    node->Parent = parent;
    node->data.val = data.val;
    node->LeftKid = NULL;
    node->RightKid = NULL;
}

ERRTREE GiveBirth(Tree *tree, Node *parent, Node* child, LeftOrRight LOR, Node_data kiddata, FILE* htmfile, long unsigned line)
{
    assert(tree);
    assert(parent);
    assert(htmfile);

    NodeInit(parent, child, kiddata);

    if ((parent->data).val == PoisonVal)
    { 
        PrintError(POISONED_PARENT, htmfile, line);
        (*child).data.val = PoisonVal;
        (*child).LeftKid = NULL;
        (*child).RightKid = NULL;
        child = NULL;
        return POISONED_PARENT;
    }

    if (LOR == left)
    {
        if (parent->LeftKid != NULL)
        {
            PrintError(TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID, htmfile, line);
            (*child).data.val = PoisonVal;
            (*child).LeftKid = NULL;
            (*child).RightKid = NULL;
            child = NULL;
            return TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID;
        }
        parent->LeftKid = child;
    }
    if (LOR == right)
    {
        if (parent->RightKid != NULL)
        {
            PrintError(TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID, htmfile, line);
            (*child).data.val = PoisonVal;
            (*child).LeftKid = NULL;
            (*child).RightKid = NULL;
            child = NULL;
            return TRYING_TO_GIVE_BIRTH_TO_EXISTING_KID;
        }
        parent->RightKid = child;
    }
    tree->size++;

    return TreeLogWrite(htmfile, tree, NormLogWidth, line);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void PrintError(ERRTREE err, FILE * htmfile, long unsigned line)
{
    assert(htmfile);

    if (err == NOERROR)
        return;

    size_t NumberOfErrors = sizeof(ErrorMessages) / sizeof(ErrorMessages[0]);

    for (size_t i = 0; i < NumberOfErrors; i++)
    {
        if (err == ErrorMessages[i].errenum)
            fprintf(htmfile, "\t<p style=\"color:Red;\">\n"
                    "%s, line = %lu\n\n", 
                    ErrorMessages[i].message, line);
    }
}

void NodeVerify(Node* node, ERRTREE *err, FILE * htmfile, long unsigned line)
{
    if (node == NULL)
        return;

    //fprintf(stderr, "%lg\n", (node->data).val);
    PrintError(*err, htmfile, line);

    CheckVal((node->data).val, err);
    CheckKids(node->LeftKid, node->RightKid, err);
    CheckLeftAdopted (node->LeftKid,  node,  err);
    CheckRightAdopted(node->RightKid, node,  err);
}

void TreeVerify(Node* root, size_t size, ERRTREE *err, FILE *htmfile,  long unsigned line, bool UpdateNodesCounter)
{
    if (root == NULL)
        return;

    NodeVerify(root, err, htmfile, line);

    static size_t nodescounter = 0;

    if (UpdateNodesCounter)
    {
        nodescounter = 0;
    }

    nodescounter++;

    CheckNodesCounter(nodescounter, size, err);

    fprintf(stderr, "%zu\n", nodescounter);

    TreeVerify(root->LeftKid,  size, err, htmfile, line, false);
    TreeVerify(root->RightKid, size, err, htmfile, line, false);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void CheckVal(double val, ERRTREE *err)
{
    if (*err != NOERROR)
        return;

    if (val == PoisonVal)
        *err = POISONERR;
}

void CheckKids(Node *Left, Node *Right, ERRTREE *err)
{
    if (*err != NOERROR)
        return;

    if (Left == NULL && Right == NULL)
        return;
    if (Left == Right)
        *err = SAMEKIDS;
}

void CheckLeftAdopted(Node* kid, Node* node, ERRTREE *err)
{
    if (*err != NOERROR)
        return;
    
    if (node->LeftKid != kid)
        *err = LEFTADOPTED;
}

void CheckRightAdopted(Node* kid, Node* node, ERRTREE *err)
{
    if (*err != NOERROR)
        return;
    
    if (node->RightKid != kid)
        *err = RIGHTADOPTED;
}

void CheckNodesCounter(size_t counter, size_t size, ERRTREE *err)
{
    if (*err != NOERROR)
        return;
    
    if(counter > size)
        *err = CYCLEORSMTH;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------

ERRTREE TreeLogWrite(FILE* htmfile, Tree *tree, int LogWidth, unsigned long line)
{
    assert(htmfile);
    assert(tree);

    static int NumOfDumps = 1;

    char DumpFileName[100] = {};
    sprintf(DumpFileName, "Dump_%d", NumOfDumps);

    TreeSvgDump(tree, DumpFileName);

    ERRTREE err = TreeLog(htmfile, tree, LogWidth, DumpFileName, line);
    NumOfDumps++;

    return err;
}

void LogHeader(FILE *htmfile)
{
    assert(htmfile);
    fprintf(htmfile,"<!DOCTYPE html>\n"
                    "<html lang=\"en\">\n"
                    "<head>\n"
                    "\t<title>My Log Yopta</title>\n"
                    "</head>\n\n"
                    "<body>\n"
            );
}

void LogEnd(FILE* htmfile, long unsigned line)
{
    assert(htmfile);
    fprintf(htmfile,"\t<p>\nline = %lu\nTree Destroyed\n</p>\n"
                    "</body>\n"
                    "</html>\n",
            line);
}

ERRTREE TreeLog(FILE * htmfile, Tree *tree, int LogWidth, const char* DumpFileName, long unsigned line)
{
    assert(htmfile);
    assert(tree);
    assert(DumpFileName);

    fprintf(htmfile,"\t<h2>DUMP</h2>\n"
                    "\t<pre>\n"     
            );

    ERRTREE err = NOERROR;

    TreeVerify(tree->root, tree->size, &err, htmfile, line, true);

    if(err != NOERROR)
    {
    PrintError(err, htmfile, line);
    fprintf(htmfile, "here's your tree:\n</p>\n");
    }
    else
    {
    fprintf(htmfile, "\t<p>\nline = %ld\nhere's your tree:\n</p>\n", line);
    }

    char *SvgDumpFileName = (char *)calloc(strlen(DumpFileName) + 5, sizeof(char));

    sprintf(SvgDumpFileName, "%s.svg", DumpFileName);

    fprintf(htmfile, "\t<img src = \"%s\" width = \"%d\"></img>\n", SvgDumpFileName, LogWidth);

    free(SvgDumpFileName);

    return err;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void NodeDotDump(Node* node, FILE *dotfile)
{
    assert(node);
    assert(dotfile);

    DrawNode(dotfile, node);
    DrawEdge(dotfile, node, node->LeftKid);
    DrawEdge(dotfile, node, node->RightKid);
}

void TreeDotDump(Node *root, FILE *dotfile)
{
    assert(dotfile);
    if (root == NULL)
        return;

    NodeDotDump(root, dotfile);

    TreeDotDump(root->LeftKid, dotfile);
    TreeDotDump(root->RightKid, dotfile);
}

void TreeSvgDump(Tree *tree, const char *filename)
{
    assert(tree);
    assert(filename);

    char *dotfilename = (char *)calloc(strlen(filename) + 14, sizeof(char));
    sprintf(dotfilename, "LogStuff/%s.dot", filename);
    fprintf(stderr, "%s\n", dotfilename);

    FILE *dotfile = fopen(dotfilename, "w");

    DrawHeader(dotfile);
    TreeDotDump(tree->root, dotfile);
    fprintf(dotfile, "}");
    fclose(dotfile);

    char *makesvg = (char *)calloc(2 * strlen(filename) + 114, sizeof(char));
    sprintf(makesvg, "dot -Tsvg LogStuff/%s.dot > LogStuff/%s.svg\n", filename, filename);
    system(makesvg);

    free(makesvg);
    free(dotfilename);
}

void DrawHeader(FILE *dotfile)
{
    assert(dotfile);

    fprintf(dotfile,
            "digraph Tree {\n"
            "\trankdir = TB;\n\n"
            "\tnode [shape=egg, fontname=\"Impact\", fontsize=14];\n\n");
}

#define NodeColor "#c172e6ff"

void DrawNode(FILE *dotfile, Node *node)
{
    assert(dotfile);
    assert(node);

    if (node->LeftKid == NULL && node->RightKid == NULL)
    {
    fprintf(dotfile,
            "\telem%p [label = <<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\" COLSPAN=\"2\">%d</TD></TR>\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\">NULL</TD>\n"
            "\t\t\t<TD BGCOLOR=\"" NodeColor "\">NULL</TD></TR>\n"
            "\t\t</TABLE>>];\n\n",
            node, (node->data).val);
    return;
    }

    if (node->LeftKid == NULL)
    {
    fprintf(dotfile,
            "\telem%p [label = <<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\" COLSPAN=\"2\">%d</TD></TR>\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\">NULL</TD>\n"
            "\t\t\t<TD BGCOLOR=\"" NodeColor "\">%d</TD></TR>\n"
            "\t\t</TABLE>>];\n\n",
            node, (node->data).val, ((node->RightKid)->data).val);
    return;
    }

    if (node->RightKid == NULL)
    {
    fprintf(dotfile,
            "\telem%p [label = <<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\" COLSPAN=\"2\">%d</TD></TR>\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\">%d</TD>\n"
            "\t\t\t<TD BGCOLOR=\"" NodeColor "\">NULL</TD></TR>\n"
            "\t\t</TABLE>>];\n\n",
            node, (node->data).val, ((node->LeftKid)->data).val);
    return;
    }

    fprintf(dotfile,
            "\telem%p [label = <<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\" COLSPAN=\"2\">%d</TD></TR>\n"
            "\t\t<TR><TD BGCOLOR=\"" NodeColor "\">%d</TD>\n"
            "\t\t\t<TD BGCOLOR=\"" NodeColor "\">%d</TD></TR>\n"
            "\t\t</TABLE>>];\n\n",
            node, (node->data).val, ((node->LeftKid)->data).val, ((node->RightKid)->data).val);
}

#undef NodeColor

void DrawEdge(FILE *dotfile, Node *node1, Node *node2)
{
    assert(dotfile);
    if (node2 == NULL)
        return;
    if (node1 == NULL)
        return;

    fprintf(dotfile, "\telem%p -> elem%p\n\n",
                    node1, node2);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void ExportTree(Node* root, FILE * stream)
{
    fprintf(stream, "(%d", root->data.val);
    if (root->LeftKid != NULL)
        ExportTree(root->LeftKid, stream);
    if (root->RightKid != NULL)
        ExportTree(root->RightKid, stream);
    fprintf(stream, ")");
}
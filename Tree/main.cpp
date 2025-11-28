#include "tree.h"

int main(void)
{
    FILE *htmfile = fopen("LogStuff/TreeLogs.htm", "w");

    Tree tree;
    Node root;
    Node_data Rootdata;

    Rootdata.val = 0;
    TreeInit(&tree, &root, Rootdata, htmfile, __LINE__);

    Node_data Ldata;
    Ldata.val = -1;
    Node kid1;
    GiveBirth(&tree, &root, &kid1, left, Ldata, htmfile, __LINE__);

    Node_data Rdata;
    Rdata.val = 1;
    Node kid2;
    GiveBirth(&tree, &root, &kid2, right, Rdata, htmfile, __LINE__);

    Node_data RRdata;
    RRdata.val = 2;
    Node kid3;
    GiveBirth(&tree, &kid2, &kid3, right, RRdata, htmfile, __LINE__);

    FILE *txtfile = fopen("LogStuff/TreeExport.txt", "w");
    ExportTree(tree.root, txtfile);
    fclose(txtfile);

    TreeDestroy(&tree, &kid3, htmfile, &kid2, __LINE__);
    KillTheEntireFamily(&tree, htmfile, __LINE__);

    fclose(htmfile);
    system("xdg-open LogStuff/TreeLogs.htm");


    return 0;
}
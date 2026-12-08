#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mll.h"

// node bst, isinya pointer ke elemen halte yang ada di list halte
// key yang dipakai adalah kode halte
typedef struct nodeBST *adrNode;
struct nodeBST {
    adrHalte halte;
    adrNode kiri;
    adrNode kanan;
};

struct BST {
    adrNode root;
};

void createBST(BST &T);
adrNode alokasiNode(adrHalte h);
bool insertBST(adrNode &root, adrNode p);
adrNode searchBST(adrNode root, string kodeHalte);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
adrNode minBST(adrNode root);
adrNode maxBST(adrNode root);
void deleteBST(adrNode &root, string kodeHalte);
int tinggiBST(adrNode root);
int jumlahNode(adrNode root);

#endif // BST_H_INCLUDED

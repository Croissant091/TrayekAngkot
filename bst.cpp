#include "bst.h"

void createBST(BST &T) {
    /* I.S. -
       F.S. bst kosong */
    T.root = nullptr;
}

adrNode alokasiNode(adrHalte h) {
    /* membuat node bst baru yang menunjuk ke halte h */
    adrNode p = new nodeBST;
    p->halte = h;
    p->kiri = nullptr;
    p->kanan = nullptr;
    return p;
}

bool insertBST(adrNode &root, adrNode p) {
    /* memasukkan p ke bst sesuai kode halte, kode lebih kecil ke kiri dan lebih besar ke kanan
       mengembalikan false kalau kode halte sudah ada, jadi p tidak dimasukkan (kode kembar ditolak) */
    bool berhasil;
    if (root == nullptr) {
        root = p;
        berhasil = true;
    } else if (p->halte->info.kodeHalte < root->halte->info.kodeHalte) {
        berhasil = insertBST(root->kiri, p);
    } else if (p->halte->info.kodeHalte > root->halte->info.kodeHalte) {
        berhasil = insertBST(root->kanan, p);
    } else {
        berhasil = false;
    }
    return berhasil;
}

adrNode searchBST(adrNode root, string kodeHalte) {
    /* mengembalikan node yang kode halte-nya sama, kalau tidak ada hasilnya nullptr */
    adrNode hasil;
    if (root == nullptr || root->halte->info.kodeHalte == kodeHalte) {
        hasil = root;
    } else if (kodeHalte < root->halte->info.kodeHalte) {
        hasil = searchBST(root->kiri, kodeHalte);
    } else {
        hasil = searchBST(root->kanan, kodeHalte);
    }
    return hasil;
}

void inOrder(adrNode root) {
    /* I.S. bst bisa kosong
       F.S. halte tampil urut kode dari kecil ke besar (kiri - akar - kanan) */
    if (root != nullptr) {
        inOrder(root->kiri);
        cout << root->halte->info.kodeHalte << " | " << root->halte->info.nama << " | " << root->halte->info.kelurahan << endl;
        inOrder(root->kanan);
    }
}

void preOrder(adrNode root) {
    /* I.S. bst bisa kosong
       F.S. halte tampil dengan urutan akar - kiri - kanan */
    if (root != nullptr) {
        cout << root->halte->info.kodeHalte << " | " << root->halte->info.nama << endl;
        preOrder(root->kiri);
        preOrder(root->kanan);
    }
}

void postOrder(adrNode root) {
    /* I.S. bst bisa kosong
       F.S. halte tampil dengan urutan kiri - kanan - akar */
    if (root != nullptr) {
        postOrder(root->kiri);
        postOrder(root->kanan);
        cout << root->halte->info.kodeHalte << " | " << root->halte->info.nama << endl;
    }
}

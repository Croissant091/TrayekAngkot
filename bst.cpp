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

adrNode minBST(adrNode root) {
    /* mengembalikan node dengan kode halte paling kecil (paling kiri), nullptr kalau bst kosong */
    adrNode p = root;
    if (p != nullptr) {
        while (p->kiri != nullptr) {
            p = p->kiri;
        }
    }
    return p;
}

adrNode maxBST(adrNode root) {
    /* mengembalikan node dengan kode halte paling besar (paling kanan), nullptr kalau bst kosong */
    adrNode p = root;
    if (p != nullptr) {
        while (p->kanan != nullptr) {
            p = p->kanan;
        }
    }
    return p;
}

void deleteBST(adrNode &root, string kodeHalte) {
    /* I.S. bst bisa kosong, kode halte belum tentu ada
       F.S. node dengan kode itu dihapus dari bst, elemen halte di list halte tidak ikut dihapus */
    if (root != nullptr) {
        if (kodeHalte < root->halte->info.kodeHalte) {
            deleteBST(root->kiri, kodeHalte);
        } else if (kodeHalte > root->halte->info.kodeHalte) {
            deleteBST(root->kanan, kodeHalte);
        } else if (root->kiri == nullptr && root->kanan == nullptr) {
            // kasus daun: langsung dihapus
            delete root;
            root = nullptr;
        } else if (root->kiri == nullptr) {
            // kasus satu anak (kanan): anak kanan naik menggantikan
            adrNode p = root;
            root = root->kanan;
            delete p;
        } else if (root->kanan == nullptr) {
            // kasus satu anak (kiri): anak kiri naik menggantikan
            adrNode p = root;
            root = root->kiri;
            delete p;
        } else {
            // kasus dua anak: isi diganti halte terkecil di subtree kanan, lalu node itu yang dihapus
            adrNode pengganti = minBST(root->kanan);
            root->halte = pengganti->halte;
            deleteBST(root->kanan, pengganti->halte->info.kodeHalte);
        }
    }
}

int tinggiBST(adrNode root) {
    /* mengembalikan tinggi bst, dihitung dari banyak level (bst kosong = 0, satu node = 1) */
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->kiri);
        int kanan = tinggiBST(root->kanan);
        if (kiri > kanan) {
            tinggi = kiri + 1;
        } else {
            tinggi = kanan + 1;
        }
    }
    return tinggi;
}

int jumlahNode(adrNode root) {
    /* mengembalikan banyak node di bst */
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + jumlahNode(root->kiri) + jumlahNode(root->kanan);
    }
    return jumlah;
}

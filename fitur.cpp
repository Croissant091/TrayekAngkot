#include "fitur.h"

bool insertHalteSetelah(adrTrayek t, adrHalte acuan, adrRelasi r) {
    /* menyisipkan r tepat setelah halte acuan di rute t (insert after)
       mengembalikan false kalau halte acuan tidak ada di rute t, jadi r tidak disisipkan */
    adrRelasi q = t->firstRelasi;
    while (q != nullptr && q->halte != acuan) {
        q = q->next;
    }
    bool berhasil = false;
    if (q != nullptr) {
        r->next = q->next;
        q->next = r;
        berhasil = true;
    }
    return berhasil;
}

void printRute(adrTrayek t) {
    /* I.S. trayek t ada
       F.S. rute trayek t tampil berurutan dari halte awal sampai halte akhir */
    cout << "Rute " << t->info.kodeTrayek << " (" << t->info.namaRute << "), angkot " << t->info.warnaAngkot << ", tarif Rp" << t->info.tarif << endl;
    adrRelasi r = t->firstRelasi;
    if (r == nullptr) {
        cout << "(belum ada halte di rute ini)" << endl;
    }
    int i = 1;
    while (r != nullptr) {
        cout << i << ". " << r->halte->info.kodeHalte << " | " << r->halte->info.nama;
        if (i == 1) {
            cout << " (awal)";
        }
        if (r->next == nullptr) {
            cout << " (akhir)";
        }
        cout << endl;
        i++;
        r = r->next;
    }
}

int posisiHalte(adrTrayek t, adrHalte h) {
    /* mengembalikan urutan halte h di rute t (mulai dari 1), hasilnya 0 kalau h tidak ada di rute */
    int posisi = 0;
    int i = 1;
    adrRelasi r = t->firstRelasi;
    while (r != nullptr && posisi == 0) {
        if (r->halte == h) {
            posisi = i;
        }
        i++;
        r = r->next;
    }
    return posisi;
}

void printTrayekLangsung(ListTrayek L, adrHalte a, adrHalte b) {
    /* I.S. halte a dan b ada
       F.S. tampil semua trayek yang melewati a lalu b (a muncul sebelum b), jadi tidak perlu transit */
    cout << "Trayek langsung dari " << a->info.kodeHalte << " (" << a->info.nama << ") ke " << b->info.kodeHalte << " (" << b->info.nama << "):" << endl;
    int ketemu = 0;
    adrTrayek t = L.first;
    while (t != nullptr) {
        int posA = posisiHalte(t, a);
        int posB = posisiHalte(t, b);
        if (posA > 0 && posB > posA) {
            ketemu++;
            cout << ketemu << ". " << t->info.kodeTrayek << " | " << t->info.namaRute << " | " << t->info.warnaAngkot << " | Rp" << t->info.tarif << " (naik di halte ke-" << posA << ", turun di halte ke-" << posB << ")" << endl;
        }
        t = t->next;
    }
    if (ketemu == 0) {
        cout << "Tidak ada trayek langsung, perlu transit." << endl;
    }
}

void cariHalteDanTrayek(BST T, ListTrayek L, string kodeHalte) {
    /* I.S. bst dan list trayek bisa kosong
       F.S. halte dicari lewat bst, kalau ketemu tampil datanya beserta trayek yang melewatinya */
    adrNode n = searchBST(T.root, kodeHalte);
    if (n == nullptr) {
        cout << "Halte dengan kode " << kodeHalte << " tidak ditemukan." << endl;
    } else {
        adrHalte h = n->halte;
        cout << "Halte     : " << h->info.kodeHalte << " | " << h->info.nama << endl;
        cout << "Kelurahan : " << h->info.kelurahan << endl;
        cout << "Dilewati " << hitungTrayekHalte(L, h) << " trayek:" << endl;
        int i = 1;
        adrTrayek t = L.first;
        while (t != nullptr) {
            int pos = posisiHalte(t, h);
            if (pos > 0) {
                cout << "   " << i << ". " << t->info.kodeTrayek << " | " << t->info.namaRute << " | " << t->info.warnaAngkot << " (halte ke-" << pos << " di rute)" << endl;
                i++;
            }
            t = t->next;
        }
        if (i == 1) {
            cout << "   (belum dilewati trayek)" << endl;
        }
    }
}

void hitungMaksTrayek(adrNode root, ListTrayek L, int &maks) {
    /* I.S. maks sudah diisi nilai awal
       F.S. maks berisi jumlah trayek paling banyak yang melewati satu halte di bst */
    if (root != nullptr) {
        hitungMaksTrayek(root->kiri, L, maks);
        int n = hitungTrayekHalte(L, root->halte);
        if (n > maks) {
            maks = n;
        }
        hitungMaksTrayek(root->kanan, L, maks);
    }
}

void printHalteJumlahTrayek(adrNode root, ListTrayek L, int jumlah, int &banyak) {
    /* I.S. banyak sudah diisi nilai awal
       F.S. halte yang dilewati tepat sebanyak jumlah trayek tampil urut kode, banyak bertambah sesuai halte yang tampil */
    if (root != nullptr) {
        printHalteJumlahTrayek(root->kiri, L, jumlah, banyak);
        if (hitungTrayekHalte(L, root->halte) == jumlah) {
            banyak++;
            cout << "   " << banyak << ". " << root->halte->info.kodeHalte << " | " << root->halte->info.nama << " | " << root->halte->info.kelurahan << endl;
        }
        printHalteJumlahTrayek(root->kanan, L, jumlah, banyak);
    }
}

void printHalteTersibukDanKosong(BST T, ListTrayek L) {
    /* I.S. bst dan list trayek bisa kosong
       F.S. tampil halte yang dilewati trayek paling banyak dan halte yang tidak dilewati trayek mana pun */
    if (T.root == nullptr) {
        cout << "Belum ada data halte." << endl;
    } else {
        int maks = 0;
        int banyak = 0;
        hitungMaksTrayek(T.root, L, maks);
        if (maks == 0) {
            cout << "Belum ada halte yang dilewati trayek." << endl;
        } else {
            cout << "Halte tersibuk (dilewati " << maks << " trayek):" << endl;
            printHalteJumlahTrayek(T.root, L, maks, banyak);
        }
        cout << "Halte yang tidak dilewati trayek mana pun:" << endl;
        banyak = 0;
        printHalteJumlahTrayek(T.root, L, 0, banyak);
        if (banyak == 0) {
            cout << "   (tidak ada, semua halte sudah dilewati trayek)" << endl;
        }
    }
}

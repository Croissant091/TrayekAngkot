#include "mll.h"

void createListTrayek(ListTrayek &L) {
    /* I.S. -
       F.S. list trayek kosong */
    L.first = nullptr;
}

void createListHalte(ListHalte &L) {
    /* I.S. -
       F.S. list halte kosong */
    L.first = nullptr;
}

adrTrayek alokasiTrayek(Trayek x) {
    /* membuat elemen trayek baru berisi x, list relasinya masih kosong */
    adrTrayek p = new elmTrayek;
    p->info = x;
    p->firstRelasi = nullptr;
    p->next = nullptr;
    return p;
}

adrHalte alokasiHalte(Halte x) {
    /* membuat elemen halte baru berisi x */
    adrHalte p = new elmHalte;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertLastTrayek(ListTrayek &L, adrTrayek p) {
    /* I.S. list trayek bisa kosong, p sudah dialokasi
       F.S. p ada di akhir list trayek */
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrTrayek q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void insertFirstHalte(ListHalte &L, adrHalte p) {
    /* I.S. list halte bisa kosong, p sudah dialokasi
       F.S. p ada di awal list halte */
    p->next = L.first;
    L.first = p;
}

adrTrayek findTrayek(ListTrayek L, string kodeTrayek) {
    /* mengembalikan alamat trayek yang kodenya sama, kalau tidak ada hasilnya nullptr */
    adrTrayek p = L.first;
    while (p != nullptr && p->info.kodeTrayek != kodeTrayek) {
        p = p->next;
    }
    return p;
}

adrHalte findHalte(ListHalte L, string kodeHalte) {
    /* mengembalikan alamat halte yang kodenya sama, kalau tidak ada hasilnya nullptr */
    adrHalte p = L.first;
    while (p != nullptr && p->info.kodeHalte != kodeHalte) {
        p = p->next;
    }
    return p;
}

void printTrayek(ListTrayek L) {
    /* I.S. list trayek bisa kosong
       F.S. semua data trayek tampil di layar */
    if (L.first == nullptr) {
        cout << "Belum ada data trayek." << endl;
    } else {
        adrTrayek p = L.first;
        int i = 1;
        while (p != nullptr) {
            cout << i << ". " << p->info.kodeTrayek << " | " << p->info.namaRute << " | " << p->info.warnaAngkot << " | Rp" << p->info.tarif << endl;
            i++;
            p = p->next;
        }
    }
}

void printHalte(ListHalte L) {
    /* I.S. list halte bisa kosong
       F.S. semua data halte tampil di layar */
    if (L.first == nullptr) {
        cout << "Belum ada data halte." << endl;
    } else {
        adrHalte p = L.first;
        int i = 1;
        while (p != nullptr) {
            cout << i << ". " << p->info.kodeHalte << " | " << p->info.nama << " | " << p->info.kelurahan << endl;
            i++;
            p = p->next;
        }
    }
}

adrRelasi alokasiRelasi(adrHalte h) {
    /* membuat elemen relasi baru yang menunjuk ke halte h */
    adrRelasi r = new elmRelasi;
    r->halte = h;
    r->next = nullptr;
    return r;
}

void insertHalteKeTrayek(adrTrayek t, adrRelasi r) {
    /* I.S. trayek t ada, r sudah dialokasi
       F.S. r ada di akhir list relasi t, jadi halte baru jadi pemberhentian terakhir */
    if (t->firstRelasi == nullptr) {
        t->firstRelasi = r;
    } else {
        adrRelasi q = t->firstRelasi;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = r;
    }
}

bool cekRelasi(adrTrayek t, adrHalte h) {
    /* mengembalikan true kalau trayek t melewati halte h */
    adrRelasi r = t->firstRelasi;
    while (r != nullptr && r->halte != h) {
        r = r->next;
    }
    return r != nullptr;
}

void printTrayekDanHalte(ListTrayek L) {
    /* I.S. list trayek bisa kosong
       F.S. tiap trayek tampil beserta urutan haltenya */
    if (L.first == nullptr) {
        cout << "Belum ada data trayek." << endl;
    } else {
        adrTrayek p = L.first;
        while (p != nullptr) {
            cout << p->info.kodeTrayek << " | " << p->info.namaRute << " (" << hitungHalteTrayek(p) << " halte)" << endl;
            adrRelasi r = p->firstRelasi;
            if (r == nullptr) {
                cout << "   (belum ada halte)" << endl;
            }
            int i = 1;
            while (r != nullptr) {
                cout << "   " << i << ". " << r->halte->info.kodeHalte << " | " << r->halte->info.nama << endl;
                i++;
                r = r->next;
            }
            p = p->next;
        }
    }
}

void deleteHalteDariTrayek(adrTrayek t, adrHalte h) {
    /* I.S. trayek t ada, halte h belum tentu ada di rute t
       F.S. relasi ke halte h dihapus dari rute t, urutan halte lain tetap */
    adrRelasi r = t->firstRelasi;
    adrRelasi prev = nullptr;
    while (r != nullptr && r->halte != h) {
        prev = r;
        r = r->next;
    }
    if (r != nullptr) {
        if (prev == nullptr) {
            t->firstRelasi = r->next;
        } else {
            prev->next = r->next;
        }
        delete r;
    }
}

void deleteTrayek(ListTrayek &L, adrTrayek t) {
    /* I.S. list trayek bisa kosong, t belum tentu ada di list
       F.S. trayek t beserta semua relasinya dihapus dari list */
    adrTrayek p = L.first;
    adrTrayek prev = nullptr;
    while (p != nullptr && p != t) {
        prev = p;
        p = p->next;
    }
    if (p != nullptr) {
        // hapus semua relasi milik trayek ini dulu
        while (p->firstRelasi != nullptr) {
            adrRelasi r = p->firstRelasi;
            p->firstRelasi = r->next;
            delete r;
        }
        if (prev == nullptr) {
            L.first = p->next;
        } else {
            prev->next = p->next;
        }
        delete p;
    }
}

void deleteHalte(ListHalte &LH, ListTrayek &LT, adrHalte h) {
    /* I.S. list halte bisa kosong, h belum tentu ada di list
       F.S. halte h dilepas dari semua trayek lalu dihapus dari list halte */
    adrTrayek t = LT.first;
    while (t != nullptr) {
        deleteHalteDariTrayek(t, h);
        t = t->next;
    }
    adrHalte p = LH.first;
    adrHalte prev = nullptr;
    while (p != nullptr && p != h) {
        prev = p;
        p = p->next;
    }
    if (p != nullptr) {
        if (prev == nullptr) {
            LH.first = p->next;
        } else {
            prev->next = p->next;
        }
        delete p;
    }
}

int hitungHalteTrayek(adrTrayek t) {
    /* mengembalikan jumlah halte yang dilewati trayek t */
    int jumlah = 0;
    adrRelasi r = t->firstRelasi;
    while (r != nullptr) {
        jumlah++;
        r = r->next;
    }
    return jumlah;
}

int hitungTrayekHalte(ListTrayek L, adrHalte h) {
    /* mengembalikan jumlah trayek yang melewati halte h */
    int jumlah = 0;
    adrTrayek t = L.first;
    while (t != nullptr) {
        if (cekRelasi(t, h)) {
            jumlah++;
        }
        t = t->next;
    }
    return jumlah;
}

void printHalteDanTrayek(ListHalte LH, ListTrayek LT) {
    /* I.S. list halte dan list trayek bisa kosong
       F.S. tiap halte tampil beserta trayek yang melewatinya */
    if (LH.first == nullptr) {
        cout << "Belum ada data halte." << endl;
    } else {
        adrHalte h = LH.first;
        while (h != nullptr) {
            int jumlah = hitungTrayekHalte(LT, h);
            cout << h->info.kodeHalte << " | " << h->info.nama << " (" << jumlah << " trayek)" << endl;
            if (jumlah == 0) {
                cout << "   (belum dilewati trayek)" << endl;
            }
            adrTrayek t = LT.first;
            while (t != nullptr) {
                if (cekRelasi(t, h)) {
                    cout << "   - " << t->info.kodeTrayek << " | " << t->info.namaRute << endl;
                }
                t = t->next;
            }
            h = h->next;
        }
    }
}

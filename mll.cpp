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
            cout << p->info.kodeTrayek << " | " << p->info.namaRute << endl;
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

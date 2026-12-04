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
    /* membuat elemen trayek baru berisi x,
       list relasinya masih kosong */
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

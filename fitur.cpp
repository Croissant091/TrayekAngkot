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

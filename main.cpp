#include "mll.h"

int main() {
    ListTrayek LT;
    ListHalte LH;
    createListTrayek(LT);
    createListHalte(LH);

    // data contoh dari laporan tahap 1
    insertLastTrayek(LT, alokasiTrayek({"T01", "Bojongsoang - Citeureup", "Hijau", 5000}));
    insertLastTrayek(LT, alokasiTrayek({"T02", "Buah Batu - Baleendah", "Biru", 4000}));
    insertLastTrayek(LT, alokasiTrayek({"T03", "Sukapura - Baleendah", "Kuning", 6000}));

    insertFirstHalte(LH, alokasiHalte({"H01", "Halte Telkom University", "Sukapura"}));
    insertFirstHalte(LH, alokasiHalte({"H02", "Halte Dayeuhkolot", "Dayeuhkolot"}));
    insertFirstHalte(LH, alokasiHalte({"H03", "Halte Citeureup", "Citeureup"}));
    insertFirstHalte(LH, alokasiHalte({"H04", "Halte Baleendah", "Baleendah"}));
    insertFirstHalte(LH, alokasiHalte({"H05", "Halte Bojongsoang", "Bojongsoang"}));
    insertFirstHalte(LH, alokasiHalte({"H06", "Halte Buah Batu", "Buah Batu"}));
    insertFirstHalte(LH, alokasiHalte({"H07", "Halte Cipagalo", "Cipagalo"}));

    cout << "=== Daftar Trayek ===" << endl;
    printTrayek(LT);

    // halte pakai insert first, jadi yang terakhir dimasukkan tampil paling atas
    cout << endl << "=== Daftar Halte ===" << endl;
    printHalte(LH);

    cout << endl << "=== Tes Cari ===" << endl;
    adrTrayek t = findTrayek(LT, "T02");
    if (t != nullptr) {
        cout << "T02 ditemukan: " << t->info.namaRute << endl;
    }
    adrHalte h = findHalte(LH, "H09");
    if (h == nullptr) {
        cout << "H09 tidak ditemukan" << endl;
    }
    return 0;
}

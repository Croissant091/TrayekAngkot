#include "bst.h"

int main() {
    ListTrayek LT;
    ListHalte LH;
    BST T;
    createListTrayek(LT);
    createListHalte(LH);
    createBST(T);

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

    // urutan halte tiap trayek, dimasukkan dari halte awal sampai halte akhir
    insertHalteKeTrayek(findTrayek(LT, "T01"), alokasiRelasi(findHalte(LH, "H05")));
    insertHalteKeTrayek(findTrayek(LT, "T01"), alokasiRelasi(findHalte(LH, "H01")));
    insertHalteKeTrayek(findTrayek(LT, "T01"), alokasiRelasi(findHalte(LH, "H02")));
    insertHalteKeTrayek(findTrayek(LT, "T01"), alokasiRelasi(findHalte(LH, "H03")));

    insertHalteKeTrayek(findTrayek(LT, "T02"), alokasiRelasi(findHalte(LH, "H06")));
    insertHalteKeTrayek(findTrayek(LT, "T02"), alokasiRelasi(findHalte(LH, "H02")));
    insertHalteKeTrayek(findTrayek(LT, "T02"), alokasiRelasi(findHalte(LH, "H04")));

    insertHalteKeTrayek(findTrayek(LT, "T03"), alokasiRelasi(findHalte(LH, "H01")));
    insertHalteKeTrayek(findTrayek(LT, "T03"), alokasiRelasi(findHalte(LH, "H02")));
    insertHalteKeTrayek(findTrayek(LT, "T03"), alokasiRelasi(findHalte(LH, "H04")));

    // halte dimasukkan ke bst dengan urutan seperti gambar bst di laporan
    insertBST(T.root, alokasiNode(findHalte(LH, "H04")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H02")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H06")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H01")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H03")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H05")));
    insertBST(T.root, alokasiNode(findHalte(LH, "H07")));

    cout << "=== Info BST ===" << endl;
    cout << "Jumlah node : " << jumlahNode(T.root) << endl;
    cout << "Tinggi      : " << tinggiBST(T.root) << endl;
    cout << "Minimum     : " << minBST(T.root)->halte->info.kodeHalte << endl;
    cout << "Maksimum    : " << maxBST(T.root)->halte->info.kodeHalte << endl;

    // tes hapus 3 kasus: H07 daun, H06 jadi punya satu anak setelah H07 hilang, H04 akar dengan dua anak
    deleteBST(T.root, "H07");
    deleteBST(T.root, "H06");
    deleteBST(T.root, "H04");

    cout << endl << "=== Setelah hapus H07, H06, H04 ===" << endl;
    cout << "In-order:" << endl;
    inOrder(T.root);
    cout << "Pre-order:" << endl;
    preOrder(T.root);
    cout << "Jumlah node : " << jumlahNode(T.root) << endl;
    cout << "Tinggi      : " << tinggiBST(T.root) << endl;
    return 0;
}

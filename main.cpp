#include "fitur.h"

string bacaInput(string label) {
    /* menampilkan label lalu mengembalikan satu baris yang diketik pengguna */
    string s;
    cout << label;
    if (!getline(cin, s)) {
        // input habis (misalnya jendela ditutup), dianggap pilih 0 supaya program berhenti
        s = "0";
    }
    return s;
}

int keAngka(string s) {
    /* mengubah teks jadi angka, hasilnya -1 kalau kosong, terlalu panjang, atau ada karakter selain angka */
    int hasil = 0;
    bool valid = s.length() > 0 && s.length() <= 9;
    int i = 0;
    while (i < (int)s.length() && valid) {
        if (s[i] >= '0' && s[i] <= '9') {
            hasil = hasil * 10 + (s[i] - '0');
        } else {
            valid = false;
        }
        i++;
    }
    if (!valid) {
        hasil = -1;
    }
    return hasil;
}

adrTrayek pilihTrayek(ListTrayek L) {
    /* meminta kode trayek lalu mengembalikan alamatnya, nullptr (dan tampil pesan) kalau tidak ada */
    string kode = bacaInput("Kode trayek : ");
    adrTrayek t = findTrayek(L, kode);
    if (t == nullptr) {
        cout << "Trayek dengan kode " << kode << " tidak ditemukan." << endl;
    }
    return t;
}

adrHalte pilihHalte(BST T, string label) {
    /* meminta kode halte lalu mencarinya lewat bst, nullptr (dan tampil pesan) kalau tidak ada */
    string kode = bacaInput(label);
    adrNode n = searchBST(T.root, kode);
    adrHalte h = nullptr;
    if (n == nullptr) {
        cout << "Halte dengan kode " << kode << " tidak ditemukan." << endl;
    } else {
        h = n->halte;
    }
    return h;
}

void menuHalte(ListHalte &LH, ListTrayek &LT, BST &T) {
    /* I.S. list halte, list trayek, dan bst terdefinisi
       F.S. pengguna sudah menambah, menghapus, atau melihat data halte sampai memilih kembali */
    string pilihan = "";
    while (pilihan != "0") {
        cout << "--- Kelola Data Halte ---" << endl;
        cout << "1. Tambah halte" << endl;
        cout << "2. Hapus halte" << endl;
        cout << "3. Tampilkan semua halte (urut kode)" << endl;
        cout << "4. Tampilkan halte beserta trayeknya" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInput("Pilih: ");
        cout << endl;
        if (pilihan == "1") {
            string kode = bacaInput("Kode halte : ");
            if (kode == "") {
                cout << "Kode halte tidak boleh kosong." << endl;
            } else if (searchBST(T.root, kode) != nullptr) {
                cout << "Kode halte " << kode << " sudah terdaftar, data tidak ditambahkan." << endl;
            } else {
                string nama = bacaInput("Nama halte : ");
                string kelurahan = bacaInput("Kelurahan  : ");
                adrHalte h = alokasiHalte({kode, nama, kelurahan});
                insertFirstHalte(LH, h);
                insertBST(T.root, alokasiNode(h));
                cout << "Halte berhasil ditambahkan. Jumlah halte sekarang: " << jumlahNode(T.root) << endl;
            }
        } else if (pilihan == "2") {
            adrHalte h = pilihHalte(T, "Kode halte : ");
            if (h != nullptr) {
                string kode = h->info.kodeHalte;
                int jumlah = hitungTrayekHalte(LT, h);
                // node bst dihapus dulu, baru elemen halte di list (sekalian dilepas dari semua trayek)
                deleteBST(T.root, kode);
                deleteHalte(LH, LT, h);
                cout << "Halte " << kode << " dihapus dan dilepas dari " << jumlah << " trayek. Jumlah halte sekarang: " << jumlahNode(T.root) << endl;
            }
        } else if (pilihan == "3") {
            if (T.root == nullptr) {
                cout << "Belum ada data halte." << endl;
            } else {
                inOrder(T.root);
            }
        } else if (pilihan == "4") {
            printHalteDanTrayek(LH, LT);
        } else if (pilihan != "0") {
            cout << "Pilihan tidak tersedia." << endl;
        }
        if (pilihan != "0") {
            cout << endl;
        }
    }
}

void menuTrayek(ListTrayek &LT) {
    /* I.S. list trayek terdefinisi
       F.S. pengguna sudah menambah, menghapus, atau melihat data trayek sampai memilih kembali */
    string pilihan = "";
    while (pilihan != "0") {
        cout << "--- Kelola Data Trayek ---" << endl;
        cout << "1. Tambah trayek" << endl;
        cout << "2. Hapus trayek" << endl;
        cout << "3. Tampilkan semua trayek" << endl;
        cout << "4. Tampilkan trayek beserta haltenya" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInput("Pilih: ");
        cout << endl;
        if (pilihan == "1") {
            string kode = bacaInput("Kode trayek  : ");
            if (kode == "") {
                cout << "Kode trayek tidak boleh kosong." << endl;
            } else if (findTrayek(LT, kode) != nullptr) {
                cout << "Kode trayek " << kode << " sudah terdaftar, data tidak ditambahkan." << endl;
            } else {
                string namaRute = bacaInput("Nama rute    : ");
                string warna = bacaInput("Warna angkot : ");
                int tarif = keAngka(bacaInput("Tarif (Rp)   : "));
                if (tarif < 0) {
                    cout << "Tarif harus berupa angka, data tidak ditambahkan." << endl;
                } else {
                    insertLastTrayek(LT, alokasiTrayek({kode, namaRute, warna, tarif}));
                    cout << "Trayek berhasil ditambahkan." << endl;
                }
            }
        } else if (pilihan == "2") {
            adrTrayek t = pilihTrayek(LT);
            if (t != nullptr) {
                string kode = t->info.kodeTrayek;
                int jumlah = hitungHalteTrayek(t);
                deleteTrayek(LT, t);
                cout << "Trayek " << kode << " dihapus beserta " << jumlah << " relasi halte." << endl;
            }
        } else if (pilihan == "3") {
            printTrayek(LT);
        } else if (pilihan == "4") {
            printTrayekDanHalte(LT);
        } else if (pilihan != "0") {
            cout << "Pilihan tidak tersedia." << endl;
        }
        if (pilihan != "0") {
            cout << endl;
        }
    }
}

void menuAturRute(ListTrayek &LT, BST T) {
    /* I.S. list trayek dan bst terdefinisi
       F.S. pengguna sudah mengatur halte di rute trayek sampai memilih kembali */
    string pilihan = "";
    while (pilihan != "0") {
        cout << "--- Atur Halte pada Trayek ---" << endl;
        cout << "1. Tambah halte di akhir rute" << endl;
        cout << "2. Sisipkan halte setelah halte tertentu" << endl;
        cout << "3. Hapus halte dari rute" << endl;
        cout << "4. Cek apakah trayek melewati halte" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInput("Pilih: ");
        cout << endl;
        if (pilihan == "1" || pilihan == "2" || pilihan == "3" || pilihan == "4") {
            adrTrayek t = pilihTrayek(LT);
            adrHalte h = nullptr;
            if (t != nullptr) {
                h = pilihHalte(T, "Kode halte  : ");
            }
            if (t != nullptr && h != nullptr) {
                if (pilihan == "1") {
                    if (cekRelasi(t, h)) {
                        cout << "Halte " << h->info.kodeHalte << " sudah ada di rute trayek ini." << endl;
                    } else {
                        insertHalteKeTrayek(t, alokasiRelasi(h));
                        printRute(t);
                    }
                } else if (pilihan == "2") {
                    if (cekRelasi(t, h)) {
                        cout << "Halte " << h->info.kodeHalte << " sudah ada di rute trayek ini." << endl;
                    } else {
                        adrHalte acuan = pilihHalte(T, "Disisipkan setelah halte (kode): ");
                        if (acuan != nullptr) {
                            adrRelasi r = alokasiRelasi(h);
                            if (insertHalteSetelah(t, acuan, r)) {
                                printRute(t);
                            } else {
                                cout << "Halte " << acuan->info.kodeHalte << " tidak ada di rute trayek ini." << endl;
                                delete r;
                            }
                        }
                    }
                } else if (pilihan == "3") {
                    if (!cekRelasi(t, h)) {
                        cout << "Halte " << h->info.kodeHalte << " tidak ada di rute trayek ini." << endl;
                    } else {
                        deleteHalteDariTrayek(t, h);
                        printRute(t);
                    }
                } else {
                    if (cekRelasi(t, h)) {
                        cout << "Trayek " << t->info.kodeTrayek << " melewati halte " << h->info.kodeHalte << "." << endl;
                    } else {
                        cout << "Trayek " << t->info.kodeTrayek << " tidak melewati halte " << h->info.kodeHalte << "." << endl;
                    }
                    cout << "Trayek " << t->info.kodeTrayek << " melewati " << hitungHalteTrayek(t) << " halte." << endl;
                    cout << "Halte " << h->info.kodeHalte << " dilewati " << hitungTrayekHalte(LT, h) << " trayek." << endl;
                }
            }
        } else if (pilihan != "0") {
            cout << "Pilihan tidak tersedia." << endl;
        }
        if (pilihan != "0") {
            cout << endl;
        }
    }
}

void isiDataContoh(ListTrayek &LT, ListHalte &LH, BST &T) {
    /* I.S. list trayek, list halte, dan bst masih kosong
       F.S. terisi data contoh dari laporan (3 trayek, 7 halte, dan rute tiap trayek) */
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
}

void tampilInfoBST(BST T) {
    /* I.S. bst bisa kosong
       F.S. hasil traversal, minimum, maksimum, tinggi, dan jumlah node bst tampil */
    if (T.root == nullptr) {
        cout << "BST masih kosong." << endl;
    } else {
        cout << "In-order:" << endl;
        inOrder(T.root);
        cout << endl << "Pre-order:" << endl;
        preOrder(T.root);
        cout << endl << "Post-order:" << endl;
        postOrder(T.root);
        cout << endl;
        cout << "Minimum     : " << minBST(T.root)->halte->info.kodeHalte << endl;
        cout << "Maksimum    : " << maxBST(T.root)->halte->info.kodeHalte << endl;
        cout << "Tinggi      : " << tinggiBST(T.root) << endl;
        cout << "Jumlah node : " << jumlahNode(T.root) << endl;
    }
}

int main() {
    ListTrayek LT;
    ListHalte LH;
    BST T;
    createListTrayek(LT);
    createListHalte(LH);
    createBST(T);

    string pilihan = "";
    while (pilihan != "0") {
        cout << "=== APLIKASI TRAYEK ANGKOT DAN HALTE ===" << endl;
        cout << "1. Kelola Data Halte" << endl;
        cout << "2. Kelola Data Trayek" << endl;
        cout << "3. Atur Halte pada Trayek" << endl;
        cout << "4. Tampilkan Rute Trayek" << endl;
        cout << "5. Cari Halte dan Trayek yang Melewatinya" << endl;
        cout << "6. Cari Trayek Langsung Halte A ke Halte B" << endl;
        cout << "7. Halte Tersibuk dan Halte Tanpa Trayek" << endl;
        cout << "8. Info BST Halte" << endl;
        cout << "9. Isi Data Contoh" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaInput("Pilih menu: ");
        cout << endl;
        if (pilihan == "1") {
            menuHalte(LH, LT, T);
        } else if (pilihan == "2") {
            menuTrayek(LT);
        } else if (pilihan == "3") {
            menuAturRute(LT, T);
        } else if (pilihan == "4") {
            adrTrayek t = pilihTrayek(LT);
            if (t != nullptr) {
                printRute(t);
            }
        } else if (pilihan == "5") {
            cariHalteDanTrayek(T, LT, bacaInput("Kode halte : "));
        } else if (pilihan == "6") {
            adrHalte a = pilihHalte(T, "Kode halte asal   : ");
            adrHalte b = nullptr;
            if (a != nullptr) {
                b = pilihHalte(T, "Kode halte tujuan : ");
            }
            if (a != nullptr && b != nullptr) {
                if (a == b) {
                    cout << "Halte asal dan tujuan tidak boleh sama." << endl;
                } else {
                    printTrayekLangsung(LT, a, b);
                }
            }
        } else if (pilihan == "7") {
            printHalteTersibukDanKosong(T, LT);
        } else if (pilihan == "8") {
            tampilInfoBST(T);
        } else if (pilihan == "9") {
            if (LT.first == nullptr && LH.first == nullptr) {
                isiDataContoh(LT, LH, T);
                cout << "Data contoh berhasil diisi: 3 trayek dan 7 halte." << endl;
            } else {
                cout << "Data contoh hanya bisa diisi saat data trayek dan halte masih kosong." << endl;
            }
        } else if (pilihan != "0") {
            cout << "Pilihan tidak tersedia." << endl;
        }
        cout << endl;
    }
    cout << "Terima kasih sudah memakai aplikasi ini." << endl;
    return 0;
}

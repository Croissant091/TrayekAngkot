#ifndef FITUR_H_INCLUDED
#define FITUR_H_INCLUDED

#include "bst.h"

// fitur khusus 1: menyusun urutan halte dan menampilkan rute
bool insertHalteSetelah(adrTrayek t, adrHalte acuan, adrRelasi r);
void printRute(adrTrayek t);

// fitur khusus 3: trayek langsung dari halte a ke halte b
int posisiHalte(adrTrayek t, adrHalte h);
void printTrayekLangsung(ListTrayek L, adrHalte a, adrHalte b);

// fitur khusus 2: cari halte lewat bst dan tampilkan trayek yang melewatinya
void cariHalteDanTrayek(BST T, ListTrayek L, string kodeHalte);

// fitur khusus 4: halte tersibuk dan halte yang tidak dilewati trayek
void hitungMaksTrayek(adrNode root, ListTrayek L, int &maks);
void printHalteJumlahTrayek(adrNode root, ListTrayek L, int jumlah, int &banyak);
void printHalteTersibukDanKosong(BST T, ListTrayek L);

#endif // FITUR_H_INCLUDED

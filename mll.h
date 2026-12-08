#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// child: halte
struct Halte {
    string kodeHalte;
    string nama;
    string kelurahan;
};

typedef struct elmHalte *adrHalte;
struct elmHalte {
    Halte info;
    adrHalte next;
};

struct ListHalte {
    adrHalte first;
};

// relasi (ada di dalam parent)
// urutan halte di trayek ikut urutan elemen di list relasi
typedef struct elmRelasi *adrRelasi;
struct elmRelasi {
    adrHalte halte;
    adrRelasi next;
};

// parent: trayek
struct Trayek {
    string kodeTrayek;
    string namaRute;
    string warnaAngkot;
    int tarif;
};

typedef struct elmTrayek *adrTrayek;
struct elmTrayek {
    Trayek info;
    adrRelasi firstRelasi;
    adrTrayek next;
};

struct ListTrayek {
    adrTrayek first;
};

void createListTrayek(ListTrayek &L);
void createListHalte(ListHalte &L);
adrTrayek alokasiTrayek(Trayek x);
adrHalte alokasiHalte(Halte x);
void insertLastTrayek(ListTrayek &L, adrTrayek p);
void insertFirstHalte(ListHalte &L, adrHalte p);
adrTrayek findTrayek(ListTrayek L, string kodeTrayek);
adrHalte findHalte(ListHalte L, string kodeHalte);
void printTrayek(ListTrayek L);
void printHalte(ListHalte L);
adrRelasi alokasiRelasi(adrHalte h);
void insertHalteKeTrayek(adrTrayek t, adrRelasi r);
bool cekRelasi(adrTrayek t, adrHalte h);
void printTrayekDanHalte(ListTrayek L);
void deleteHalteDariTrayek(adrTrayek t, adrHalte h);
void deleteTrayek(ListTrayek &L, adrTrayek t);
void deleteHalte(ListHalte &LH, ListTrayek &LT, adrHalte h);
int hitungHalteTrayek(adrTrayek t);
int hitungTrayekHalte(ListTrayek L, adrHalte h);
void printHalteDanTrayek(ListHalte LH, ListTrayek LT);

#endif // MLL_H_INCLUDED

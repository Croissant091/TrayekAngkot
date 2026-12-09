#ifndef FITUR_H_INCLUDED
#define FITUR_H_INCLUDED

#include "bst.h"

// fitur khusus 1: menyusun urutan halte dan menampilkan rute
bool insertHalteSetelah(adrTrayek t, adrHalte acuan, adrRelasi r);
void printRute(adrTrayek t);

// fitur khusus 3: trayek langsung dari halte a ke halte b
int posisiHalte(adrTrayek t, adrHalte h);
void printTrayekLangsung(ListTrayek L, adrHalte a, adrHalte b);

#endif // FITUR_H_INCLUDED

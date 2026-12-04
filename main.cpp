#include "mll.h"

int main() {
    ListTrayek LT;
    ListHalte LH;
    createListTrayek(LT);
    createListHalte(LH);

    insertLastTrayek(LT, alokasiTrayek({"T01", "Bojongsoang - Citeureup", "Hijau", 5000}));
    insertFirstHalte(LH, alokasiHalte({"H01", "Halte Telkom University", "Sukapura"}));

    cout << "Trayek pertama : " << LT.first->info.namaRute << endl;
    cout << "Halte pertama  : " << LH.first->info.nama << endl;
    return 0;
}

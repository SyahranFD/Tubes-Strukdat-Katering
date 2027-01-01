#include "dataAwal.h"

using namespace std;

/* REZA FAHRI AFIDAN */
void tambahDataBahan(ListBahan &LB, string kode, string nama, string kategori, string satuan, int harga, float stok) {
    infoBahan X;
    X.kodeBahan = kode;
    X.namaBahan = nama;
    X.kategori = kategori;
    X.satuan = satuan;
    X.hargaPerSatuan = harga;
    X.stok = stok;
    insertFirstBahan(LB, alokasiBahan(X));
}

/* REZA FAHRI AFIDAN */
adrResep tambahDataResep(ListResep &LR, string kode, string nama, string kategori) {
    infoResep X;
    X.kodeResep = kode;
    X.namaMasakan = nama;
    X.kategori = kategori;
    X.estimasiBiaya = 0;
    adrResep R = alokasiResep(X);
    insertLastResep(LR, R);
    return R;
}

/* REZA FAHRI AFIDAN */
void dataAwal(ListBahan &LB, ListResep &LR) {
    // insert first, jadi diisi dari kode terakhir agar B01 berada di awal
    tambahDataBahan(LB, "B08", "Susu Cair", "Cairan", "L", 18000, 2);
    tambahDataBahan(LB, "B07", "Ayam", "Protein", "kg", 40000, 10);
    tambahDataBahan(LB, "B06", "Kunyit", "Bumbu", "kg", 24000, 0.5);
    tambahDataBahan(LB, "B05", "Santan", "Cairan", "L", 30000, 0);
    tambahDataBahan(LB, "B04", "Minyak Goreng", "Minyak", "L", 20000, 3);
    tambahDataBahan(LB, "B03", "Bawang Merah", "Bumbu", "kg", 36000, 2);
    tambahDataBahan(LB, "B02", "Telur", "Protein", "butir", 2500, 60);
    tambahDataBahan(LB, "B01", "Beras", "Pokok", "kg", 14000, 20);

    adrResep R = tambahDataResep(LR, "R01", "Paket Nasi Goreng Telur", "Paket Nasi");
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B01"), 0.15));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B02"), 1));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B03"), 0.03));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B04"), 0.03));

    R = tambahDataResep(LR, "R02", "Paket Nasi Ayam Goreng", "Paket Nasi");
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B01"), 0.15));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B07"), 0.16));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B04"), 0.04));

    R = tambahDataResep(LR, "R03", "Paket Nasi Kuning Ayam", "Paket Nasi");
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B01"), 0.15));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B05"), 0.05));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B06"), 0.005));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B07"), 0.16));

    R = tambahDataResep(LR, "R04", "Paket Nasi Telur Ceplok", "Paket Nasi");
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B01"), 0.15));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B02"), 1));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B04"), 0.02));

    R = tambahDataResep(LR, "R05", "Paket Nasi Telur Dadar", "Paket Nasi");
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B01"), 0.15));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B02"), 1));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B03"), 0.02));
    insertLastRelasi(R, alokasiRelasi(searchBahan(LB, "B04"), 0.02));
}

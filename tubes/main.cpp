#include <iostream>
#include "menu.h"
#include "dataAwal.h"

using namespace std;

/* REZA FAHRI AFIDAN */
int main() {
    ListBahan LB;
    ListResep LR;
    ListPesanan LP;
    adrNode root;

    createListBahan(LB);
    createListResep(LR);
    createListPesanan(LP);
    createTree(root);
    dataAwal(LB, LR);
    bangunPohonBiaya(LR, root);

    int pilihan;
    do {
        tampilJudul("SISTEM MANAJEMEN RESEP DAN BAHAN KATERING");
        cout << "1. Kelola resep" << endl;
        cout << "2. Kelola bahan" << endl;
        cout << "3. Kelola takaran" << endl;
        cout << "4. Pohon biaya resep" << endl;
        cout << "5. Masak resep" << endl;
        cout << "6. Cari resep sesuai anggaran" << endl;
        cout << "7. Laporan stok dan pemakaian" << endl;
        cout << "8. Daftar belanja" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaPilihan(8);

        if (pilihan == 1) {
            kelolaResep(LR, LP, root);
        } else if (pilihan == 2) {
            kelolaBahan(LB, LR, root);
        } else if (pilihan == 3) {
            kelolaTakaran(LB, LR, root);
        } else if (pilihan == 4) {
            menuPohonBiaya(LR, root);
        } else if (pilihan == 5) {
            menuMasak(LR);
        } else if (pilihan == 6) {
            menuCariAnggaran(LR, root);
        } else if (pilihan == 7) {
            menuLaporan(LB, LR);
        } else if (pilihan == 8) {
            menuBelanja(LB, LR, LP);
        }
    } while (pilihan != 0);

    cout << ">> Program selesai." << endl;
    return 0;
}

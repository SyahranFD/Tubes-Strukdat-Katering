#include <iostream>
#include "tree.h"

using namespace std;

void pilihOpsi(int opsi, ListResep &L1, ListBahan &L2, BinTree &T){
    switch (opsi) {
        case 1:
            //submenu
        case 2:
            //submenu
        case 3:
            //submenu
        case 4:
            void menuPohonBiaya(L1, &T);
        case 5:
            //submenu
        case 6:
            void menuCariAnggaran(T);
        case 7:
            //submenu
        case 8:
            //submenu
        case 0:
            cout << "Program selesai.\n";
            return;

    }
}

int main()
{
    int opsi = -1;
    while (opsi != 0) {
        cout << "\n=============================================\n";
        cout << "   SISTEM MANAJEMEN KATERING (NINE ELEPHANT)\n";
        cout << "=============================================\n";
        cout << "1. Kelola Resep\n";
        cout << "2. Kelola Bahan\n";
        cout << "3. Kelola Takaran Resep\n";
        cout << "4. Pohon Biaya Resep (BST)\n";
        cout << "5. Masak Resep\n";
        cout << "6. Cari Resep Sesuai Anggaran\n";
        cout << "7. Laporan Bahan Terbanyak & Resep Stok Habis\n";
        cout << "8. Daftar Belanja Pesanan\n";
        cout << "0. Keluar\n";
        cout << "---------------------------------------------\n";
        cout << "Pilih menu [0-8]: ";
        cin >> opsi;

        while (opsi < 0 || opsi > 8) {
            cout << "Pilihan tidak valid. Masukkan angka 0-8: ";
            cin >> opsi;
        }

        pilihOpsi(opsi, L1, L2, T);
    }
    return 0;
}

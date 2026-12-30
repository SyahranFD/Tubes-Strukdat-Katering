#include <iostream>
#include "tree.h"

using namespace std;

void menuPohonBiaya(ListResep L1, BinTree &T) {
    int sub = -1;
    while (sub != 0) {
        cout << "\n--- POHON BIAYA RESEP (BST) ---\n";
        cout << "1. Urutkan Biaya Termurah - Termahal (In-Order)\n";
        cout << "2. Traversal Pre-Order\n";
        cout << "3. Traversal Post-Order\n";
        cout << "4. Resep Termurah (Min) & Termahal (Max)\n";
        cout << "5. Statistik Pohon (Tinggi & Jumlah Node)\n";
        cout << "6. Sinkronkan Ulang Pohon dari List Resep\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih [0-6]: ";
        cin >> sub;

        while (sub < 0 || sub > 6) {
            cout << "Pilihan tidak valid. Masukkan angka 0-6: ";
            cin >> sub;
        }

        switch (sub) {
            case 1:
                inOrder(T.root);
                break;
            case 2:
                preOrder(T.root);
                break;
            case 3:
                postOrder(T.root);
                break;
            case 4:
                tampilkanMinMax(T.root);
                break;
            case 5:
                tampilkanStatistikTree(T.root);
                break;
            case 6:
                bangunPohonBiaya(L1, T);
                break;
            case 0:
                return;
        }
    }
}

void menuCariAnggaran(BinTree T) {
    int minB, maxB;
    cout << "\n--- CARI RESEP SESUAI ANGGARAN ---\n";
    cout << "Masukkan anggaran minimum (Rp): ";
    cin >> minB;
    cout << "Masukkan anggaran maksimum (Rp): ";
    cin >> maxB;

    cariRentangBiaya(T.root, minB, maxB);
}

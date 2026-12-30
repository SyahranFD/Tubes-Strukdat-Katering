#include "tree.h"

// nambah data resep ke tree
void tambahKeTree(BinTree &T, string id, string nama, int biaya) {
    InfoBiayaResep data;
    data.estimasiBiaya = biaya;
    data.idResep = id;
    data.namaResep = nama;
    data.pResep = nullptr; // Belum terhubung ke MLL sebelum merge

    adrNode p = alokasiNode(data);
    insertNode(T.root, p);
}

// --- Bagian List ---
void dataAwalList(ListResep &L1, ListBahan &L2) {
    // mausukkin datanya
}

// --- Bagian Tree ---
void dataAwalTree(BinTree &T) {
    // root
    tambahKeTree(T, "R07", "Ayam Goreng Tepung Crispy", 25000);

    // h2
    tambahKeTree(T, "R03", "Telur Balado Spesial", 15000);
    tambahKeTree(T, "R11", "Gurame Bakar Kecap Pedas", 42000);

    // h3
    tambahKeTree(T, "R02", "Tahu Tempe Bacem", 12000);
    tambahKeTree(T, "R06", "Perkedel Kentang Daging", 22000);
    tambahKeTree(T, "R09", "Ayam Bakar Kecap Madu", 30000);
    tambahKeTree(T, "R13", "Paket Nasi Box Ayam Komplit", 55000);

    // yang ini ngasal aja hirarkinya
    tambahKeTree(T, "R01", "Tumis Kangkung Terasi", 8000);        // nilaiMin
    tambahKeTree(T, "R04", "Gado-Gado Siram Kacang", 15000);      // buat uji kembar sama R03
    tambahKeTree(T, "R05", "Nasi Goreng Kampung", 18000);
    tambahKeTree(T, "R08", "Soto Ayam Kuah Kuning", 25000);       // buat uji kembar sama R07
    tambahKeTree(T, "R10", "Kare Ayam Kentang Wortel", 35000);
    tambahKeTree(T, "R12", "Udang Saus Tiram Spesial", 42000);    // buat uji kembar sama R11
    tambahKeTree(T, "R14", "Rendang Daging Sapi Padang", 88000);  // nilaiMax
}

// --- Buat Manggil ---
void dataAwal(ListResep &L1, ListBahan &L2, BinTree &T) {
    dataAwalList(L1, L2);
    dataAwalTree(T);
}

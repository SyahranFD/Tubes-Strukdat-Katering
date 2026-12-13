#include <iostream>
#include "katering.h"

using namespace std;

// pembulatan float bisa membuat stok yang pas dianggap kurang
const float TOLERANSI_STOK = 0.0001;

void createListBahan(ListBahan &LB) {
    LB.first = nullptr;
}

void createListResep(ListResep &LR) {
    LR.first = nullptr;
    LR.last = nullptr;
}

void createListPesanan(ListPesanan &LP) {
    LP.first = nullptr;
}

adrBahan alokasiBahan(infoBahan X) {
    adrBahan P = new elmBahan;
    P->info = X;
    P->next = nullptr;
    return P;
}

adrResep alokasiResep(infoResep X) {
    adrResep P = new elmResep;
    P->info = X;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

adrRelasi alokasiRelasi(adrBahan B, float takaran) {
    adrRelasi P = new elmRelasi;
    P->takaran = takaran;
    P->bahan = B;
    P->next = nullptr;
    return P;
}

adrPesanan alokasiPesanan(adrResep R, int porsi) {
    adrPesanan P = new elmPesanan;
    P->resep = R;
    P->porsi = porsi;
    P->next = nullptr;
    return P;
}

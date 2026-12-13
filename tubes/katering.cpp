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

adrResep searchResep(ListResep LR, string kodeResep) {
    adrResep P = LR.first;
    while (P != nullptr && P->info.kodeResep != kodeResep) {
        P = P->next;
    }
    return P;
}

void insertLastResep(ListResep &LR, adrResep R) {
    R->next = nullptr;
    if (LR.first == nullptr) {
        LR.first = R;
        LR.last = R;
    } else {
        LR.last->next = R;
        LR.last = R;
    }
}

void deleteResep(ListResep &LR, adrNode &root, adrResep R) {
    deleteNode(root, R->info.estimasiBiaya, R->info.kodeResep);

    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        R->firstRelasi = P->next;
        delete P;
        P = R->firstRelasi;
    }

    if (R == LR.first) {
        LR.first = R->next;
        if (LR.first == nullptr) {
            LR.last = nullptr;
        }
    } else {
        adrResep Q = LR.first;
        while (Q->next != R) {
            Q = Q->next;
        }
        Q->next = R->next;
        if (R == LR.last) {
            LR.last = Q;
        }
    }
    delete R;
}

void tampilResep(ListResep LR) {
    if (LR.first == nullptr) {
        cout << "Belum ada resep." << endl;
    }
    adrResep R = LR.first;
    while (R != nullptr) {
        cout << R->info.kodeResep << " - " << R->info.namaMasakan << endl;
        cout << "  Kategori       : " << R->info.kategori << endl;
        cout << "  Porsi dasar    : " << R->info.jumlahPorsi << endl;
        cout << "  Estimasi biaya : Rp" << R->info.estimasiBiaya << endl;
        if (R->firstRelasi == nullptr) {
            cout << "  Belum ada bahan." << endl;
        } else {
            cout << "  Bahan:" << endl;
        }
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            cout << "  - " << P->bahan->info.namaBahan << ": " << P->takaran
                 << " " << P->bahan->info.satuan << endl;
            P = P->next;
        }
        R = R->next;
    }
}

int hitungBahanResep(adrResep R) {
    int jumlah = 0;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

float hitungBiaya(adrResep R) {
    float total = 0;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        total = total + P->takaran * P->bahan->info.hargaPerSatuan;
        P = P->next;
    }
    return total;
}

bool cekRelasi(adrResep R, adrBahan B) {
    adrRelasi P = R->firstRelasi;
    while (P != nullptr && P->bahan != B) {
        P = P->next;
    }
    return P != nullptr;
}

void insertLastRelasi(adrResep R, adrRelasi P) {
    P->next = nullptr;
    if (R->firstRelasi == nullptr) {
        R->firstRelasi = P;
    } else {
        adrRelasi Q = R->firstRelasi;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteRelasi(adrResep R, adrBahan B) {
    adrRelasi Prec = nullptr;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr && P->bahan != B) {
        Prec = P;
        P = P->next;
    }
    if (P != nullptr) {
        if (Prec == nullptr) {
            R->firstRelasi = P->next;
        } else {
            Prec->next = P->next;
        }
        delete P;
    }
}

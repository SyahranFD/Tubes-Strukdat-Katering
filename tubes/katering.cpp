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

bool cekStokResep(adrResep R, int porsi) {
    bool cukup = true;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr && cukup) {
        float kebutuhan = P->takaran * porsi / R->info.jumlahPorsi;
        if (P->bahan->info.stok + TOLERANSI_STOK < kebutuhan) {
            cukup = false;
        }
        P = P->next;
    }
    return cukup;
}

void kurangiStokResep(adrResep R, int porsi) {
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        float kebutuhan = P->takaran * porsi / R->info.jumlahPorsi;
        P->bahan->info.stok = P->bahan->info.stok - kebutuhan;
        if (P->bahan->info.stok < TOLERANSI_STOK) {
            P->bahan->info.stok = 0;
        }
        P = P->next;
    }
}

void masakResep(adrResep R, int porsi) {
    if (porsi <= 0) {
        cout << "Jumlah porsi harus lebih dari 0." << endl;
    } else if (R->firstRelasi == nullptr) {
        cout << "Resep belum memiliki bahan." << endl;
    } else if (cekStokResep(R, porsi)) {
        kurangiStokResep(R, porsi);
        cout << R->info.namaMasakan << " berhasil dimasak untuk " << porsi
             << " porsi." << endl;
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            cout << "  Sisa " << P->bahan->info.namaBahan << ": "
                 << P->bahan->info.stok << " " << P->bahan->info.satuan << endl;
            P = P->next;
        }
    } else {
        cout << "Stok tidak cukup, " << R->info.namaMasakan << " batal dimasak."
             << endl;
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            float kebutuhan = P->takaran * porsi / R->info.jumlahPorsi;
            if (P->bahan->info.stok + TOLERANSI_STOK < kebutuhan) {
                cout << "  " << P->bahan->info.namaBahan << " kurang "
                     << kebutuhan - P->bahan->info.stok << " "
                     << P->bahan->info.satuan << endl;
            }
            P = P->next;
        }
    }
}

void resepTidakDapatDimasak(ListResep LR) {
    bool ada = false;
    adrResep R = LR.first;
    while (R != nullptr) {
        if (!cekStokResep(R, R->info.jumlahPorsi)) {
            cout << R->info.kodeResep << " - " << R->info.namaMasakan << endl;
            ada = true;
        }
        R = R->next;
    }
    if (!ada) {
        cout << "Semua resep dapat dimasak." << endl;
    }
}

/* ===== ALFANDI HASSAN - MENU 2: KELOLA BAHAN ===== */

adrBahan searchBahan(ListBahan LB, string kodeBahan) {
    adrBahan P = LB.first;
    while (P != nullptr && P->info.kodeBahan != kodeBahan) {
        P = P->next;
    }
    return P;
}

void insertFirstBahan(ListBahan &LB, adrBahan P) {
    if (P != nullptr) {
        bool kodeUnik = searchBahan(LB, P->info.kodeBahan) == nullptr;
        bool nilaiValid = P->info.hargaPerSatuan >= 0 && P->info.stok >= 0;
        if (kodeUnik && nilaiValid) {
            P->next = LB.first;
            LB.first = P;
        }
    }
}

void deleteBahan(ListBahan &LB, ListResep LR, adrNode &root, adrBahan B) {
    if (B != nullptr && LB.first != nullptr) {
        adrBahan target = LB.first;
        while (target != nullptr && target != B) {
            target = target->next;
        }
        if (target != nullptr) {
            adrResep R = LR.first;
            while (R != nullptr) {
                bool terdampak = false;
                while (cekRelasi(R, target)) {
                    deleteRelasi(R, target);
                    terdampak = true;
                }
                if (terdampak) {
                    perbaruiNodeResep(root, R);
                }
                R = R->next;
            }

            if (LB.first == target) {
                LB.first = target->next;
            } else {
                adrBahan prec = LB.first;
                while (prec != nullptr && prec->next != target) {
                    prec = prec->next;
                }
                if (prec != nullptr) {
                    prec->next = target->next;
                }
            }
            delete target;
        }
    }
}

void tampilBahan(ListBahan LB, ListResep LR) {
    if (LB.first == nullptr) {
        cout << "Belum ada bahan." << endl;
    }
    adrBahan P = LB.first;
    while (P != nullptr) {
        cout << P->info.kodeBahan << " - " << P->info.namaBahan << endl;
        cout << "  Kategori : " << P->info.kategoriBahan << endl;
        cout << "  Harga    : Rp" << P->info.hargaPerSatuan << endl;
        cout << "  Stok     : " << P->info.stok << " " << P->info.satuan << endl;
        cout << "  Dipakai  :";
        bool dipakai = false;
        adrResep R = LR.first;
        while (R != nullptr) {
            if (cekRelasi(R, P)) {
                if (dipakai) {
                    cout << ",";
                }
                cout << " " << R->info.kodeResep << " (" << R->info.namaMasakan << ")";
                dipakai = true;
            }
            R = R->next;
        }
        if (!dipakai) {
            cout << " belum ada";
        }
        cout << endl;
        P = P->next;
    }
}

int hitungResepBahan(ListResep LR, adrBahan B) {
    int jumlah = 0;
    if (B != nullptr) {
        adrResep R = LR.first;
        while (R != nullptr) {
            if (cekRelasi(R, B)) {
                jumlah++;
            }
            R = R->next;
        }
    }
    return jumlah;
}

void ubahHargaBahan(ListResep LR, adrNode &root, adrBahan B, int hargaBaru) {
    if (B != nullptr && hargaBaru >= 0 && B->info.hargaPerSatuan != hargaBaru) {
        B->info.hargaPerSatuan = hargaBaru;
        adrResep R = LR.first;
        while (R != nullptr) {
            if (cekRelasi(R, B)) {
                perbaruiNodeResep(root, R);
            }
            R = R->next;
        }
    }
}

void saranPengganti(ListBahan LB, adrBahan B) {
    if (B != nullptr && LB.first != nullptr) {
        adrBahan asal = LB.first;
        while (asal != nullptr && asal != B) {
            asal = asal->next;
        }
        if (asal != nullptr) {
            cout << "Saran pengganti untuk " << asal->info.namaBahan << ":" << endl;
            bool ada = false;
            if (!asal->info.kategoriBahan.empty()) {
                adrBahan P = LB.first;
                while (P != nullptr) {
                    if (P != asal &&
                        P->info.kategoriBahan == asal->info.kategoriBahan &&
                        P->info.stok > 0) {
                        cout << "  " << P->info.kodeBahan << " - " << P->info.namaBahan
                             << " (stok " << P->info.stok << " " << P->info.satuan << ")"
                             << endl;
                        ada = true;
                    }
                    P = P->next;
                }
            }
            if (!ada) {
                cout << "  Tidak ada bahan pengganti." << endl;
            }
        }
    }
}

/* ===== AKHIR ALFANDI HASSAN - MENU 2: KELOLA BAHAN ===== */

/* ===== ALFANDI HASSAN - BAGIAN MENU 7: BAHAN TERBANYAK ===== */

void bahanTerbanyak(ListBahan LB, ListResep LR) {
    if (LB.first == nullptr) {
        cout << "Belum ada bahan." << endl;
    } else {
        int maksimum = 0;
        adrBahan B = LB.first;
        while (B != nullptr) {
            int jumlah = hitungResepBahan(LR, B);
            if (jumlah > maksimum) {
                maksimum = jumlah;
            }
            B = B->next;
        }

        if (maksimum == 0) {
            cout << "Belum ada bahan yang digunakan dalam resep." << endl;
        } else {
            cout << "Bahan yang paling banyak digunakan:" << endl;
            B = LB.first;
            while (B != nullptr) {
                int jumlah = hitungResepBahan(LR, B);
                if (jumlah == maksimum) {
                    cout << "  " << B->info.kodeBahan << " - " << B->info.namaBahan
                         << " (" << jumlah << " resep)" << endl;
                }
                B = B->next;
            }
        }
    }
}

/* ===== AKHIR ALFANDI HASSAN - BAGIAN MENU 7 ===== */

/* ===== ALFANDI HASSAN - MENU 8: DAFTAR BELANJA ===== */

void insertLastPesanan(ListPesanan &LP, adrPesanan P) {
    if (P != nullptr && P->resep != nullptr && P->porsi > 0 &&
        P->resep->firstRelasi != nullptr && P->resep->info.jumlahPorsi > 0) {
        adrPesanan Q = LP.first;
        adrPesanan tail = nullptr;
        bool sudahAda = false;
        while (Q != nullptr) {
            if (Q == P) {
                sudahAda = true;
            }
            tail = Q;
            Q = Q->next;
        }
        if (!sudahAda) {
            P->next = nullptr;
            if (tail == nullptr) {
                LP.first = P;
            } else {
                tail->next = P;
            }
        }
    }
}

float hitungKebutuhanBahan(ListPesanan LP, adrBahan B) {
    double total = 0;
    if (B != nullptr) {
        adrPesanan P = LP.first;
        while (P != nullptr) {
            if (P->resep != nullptr && P->resep->info.jumlahPorsi > 0 &&
                P->porsi > 0) {
                adrRelasi R = P->resep->firstRelasi;
                while (R != nullptr) {
                    if (R->bahan == B) {
                        total += static_cast<double>(R->takaran) * P->porsi /
                                 P->resep->info.jumlahPorsi;
                    }
                    R = R->next;
                }
            }
            P = P->next;
        }
    }
    return static_cast<float>(total);
}

void daftarBelanja(ListBahan LB, ListPesanan LP) {
    if (LP.first == nullptr) {
        cout << "Belum ada pesanan." << endl;
    } else if (LB.first == nullptr) {
        cout << "Belum ada bahan." << endl;
    } else {
        bool adaKekurangan = false;
        double totalBiaya = 0;
        adrBahan B = LB.first;
        while (B != nullptr) {
            float kebutuhan = hitungKebutuhanBahan(LP, B);
            double kekurangan = static_cast<double>(kebutuhan) - B->info.stok;
            if (kekurangan > TOLERANSI_STOK) {
                if (!adaKekurangan) {
                    cout << "Daftar belanja:" << endl;
                }
                adaKekurangan = true;
                double biaya = kekurangan * B->info.hargaPerSatuan;
                cout << "  " << B->info.kodeBahan << " - " << B->info.namaBahan
                     << ": kurang " << kekurangan << " " << B->info.satuan
                     << " (Rp" << biaya << ")" << endl;
                totalBiaya += biaya;
            }
            B = B->next;
        }

        if (adaKekurangan) {
            cout << "Total perkiraan biaya: Rp" << totalBiaya << endl;
        } else {
            cout << "Semua bahan mencukupi." << endl;
        }
    }
}

void kosongkanPesanan(ListPesanan &LP) {
    while (LP.first != nullptr) {
        adrPesanan P = LP.first;
        LP.first = LP.first->next;
        delete P;
    }
    LP.first = nullptr;
}

/* ===== AKHIR ALFANDI HASSAN - MENU 8 ===== */

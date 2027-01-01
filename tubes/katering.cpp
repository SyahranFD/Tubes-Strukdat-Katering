#include <iostream>
#include "katering.h"

using namespace std;

// pembulatan float bisa membuat stok yang pas dianggap kurang
const float TOLERANSI_STOK = 0.0001;

/* SYAHRAN FADHIL DAFANINDRA */
void createListBahan(ListBahan &LB) {
    LB.first = nullptr;
}

/* SYAHRAN FADHIL DAFANINDRA */
void createListResep(ListResep &LR) {
    LR.first = nullptr;
}

/* SYAHRAN FADHIL DAFANINDRA */
void createListPesanan(ListPesanan &LP) {
    LP.first = nullptr;
}

/* SYAHRAN FADHIL DAFANINDRA */
adrBahan alokasiBahan(infoBahan X) {
    adrBahan P = new elmBahan;
    P->info = X;
    P->next = nullptr;
    return P;
}

/* SYAHRAN FADHIL DAFANINDRA */
adrResep alokasiResep(infoResep X) {
    adrResep P = new elmResep;
    P->info = X;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

/* SYAHRAN FADHIL DAFANINDRA */
adrRelasi alokasiRelasi(adrBahan B, float takaran) {
    adrRelasi P = new elmRelasi;
    P->takaran = takaran;
    P->bahan = B;
    P->next = nullptr;
    return P;
}

/* SYAHRAN FADHIL DAFANINDRA */
adrPesanan alokasiPesanan(adrResep R, int porsi) {
    adrPesanan P = new elmPesanan;
    P->resep = R;
    P->porsi = porsi;
    P->next = nullptr;
    return P;
}

/* SYAHRAN FADHIL DAFANINDRA */
adrResep searchResep(ListResep LR, string kodeResep) {
    adrResep P = LR.first;
    while (P != nullptr && P->info.kodeResep != kodeResep) {
        P = P->next;
    }
    return P;
}

/* SYAHRAN FADHIL DAFANINDRA */
void insertLastResep(ListResep &LR, adrResep R) {
    if (LR.first == nullptr) {
        LR.first = R;
    } else {
        adrResep Q = LR.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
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
    } else {
        adrResep Q = LR.first;
        while (Q->next != R) {
            Q = Q->next;
        }
        Q->next = R->next;
    }
    delete R;
}

/* SYAHRAN FADHIL DAFANINDRA */
string teksBulat(double nilai) {
    double pembagi = 1;
    while (nilai / pembagi >= 10) {
        pembagi = pembagi * 10;
    }
    string hasil = "";
    while (pembagi >= 1) {
        int digit = (int)(nilai / pembagi);
        hasil = hasil + (char)('0' + digit);
        nilai = nilai - digit * pembagi;
        pembagi = pembagi / 10;
    }
    return hasil;
}

/* SYAHRAN FADHIL DAFANINDRA */
string teksAngka(double nilai) {
    string hasil = teksBulat(nilai * 1000 + 0.5);
    while (hasil.length() < 4) {
        hasil = "0" + hasil;
    }
    string bulat = hasil.substr(0, hasil.length() - 3);
    string pecahan = hasil.substr(hasil.length() - 3);
    while (pecahan != "" && pecahan[pecahan.length() - 1] == '0') {
        pecahan = pecahan.substr(0, pecahan.length() - 1);
    }
    if (pecahan != "") {
        bulat = bulat + "." + pecahan;
    }
    return bulat;
}

/* SYAHRAN FADHIL DAFANINDRA */
string teksRupiah(double nilai) {
    string angka = teksBulat(nilai);
    int posisi = angka.length() - 3;
    while (posisi > 0) {
        angka = angka.substr(0, posisi) + "." + angka.substr(posisi);
        posisi = posisi - 3;
    }
    return "Rp" + angka;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilKolom(string teks, int lebar) {
    cout << teks;
    int panjang = teks.length();
    for (int i = panjang; i < lebar; i++) {
        cout << " ";
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilSel(string teks, int lebar) {
    cout << "| ";
    tampilKolom(teks, lebar);
    cout << " ";
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilJudul(string judul) {
    cout << endl;
    cout << "==================================================" << endl;
    cout << "  " << judul << endl;
    cout << "==================================================" << endl;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilGarisTabel() {
    cout << "+------+--------------------------+----------------+" << endl;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilBarisTabel(string kolom1, string kolom2, string kolom3) {
    tampilSel(kolom1, 4);
    tampilSel(kolom2, 24);
    tampilSel(kolom3, 14);
    cout << "|" << endl;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilJudulTabel(string kolom1, string kolom2, string kolom3) {
    tampilGarisTabel();
    tampilBarisTabel(kolom1, kolom2, kolom3);
    tampilGarisTabel();
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilBarisResep(adrResep R) {
    tampilBarisTabel(R->info.kodeResep, R->info.namaMasakan, teksRupiah(R->info.estimasiBiaya));
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilDetailResep(adrResep R) {
    const string BINGKAI = "+------------------------------------------------+";
    const string GARIS = "+----+--------------------------+----------------+";
    cout << BINGKAI << endl;
    tampilSel(R->info.kodeResep + " - " + R->info.namaMasakan, 46);
    cout << "|" << endl;
    cout << BINGKAI << endl;
    tampilSel("Kategori       : " + R->info.kategori, 46);
    cout << "|" << endl;
    tampilSel("Estimasi biaya : " + teksRupiah(R->info.estimasiBiaya) + " per porsi", 46);
    cout << "|" << endl;
    cout << GARIS << endl;
    if (R->firstRelasi == nullptr) {
        tampilSel("Belum ada bahan.", 46);
        cout << "|" << endl;
    } else {
        tampilSel("No", 2);
        tampilSel("Bahan", 24);
        tampilSel("Takaran/porsi", 14);
        cout << "|" << endl;
        cout << GARIS << endl;
        int nomor = 1;
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            tampilSel(teksBulat(nomor), 2);
            tampilSel(P->bahan->info.namaBahan, 24);
            tampilSel(teksAngka(P->takaran) + " " + P->bahan->info.satuan, 14);
            cout << "|" << endl;
            nomor++;
            P = P->next;
        }
    }
    cout << GARIS << endl << endl;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tampilResep(ListResep LR) {
    if (LR.first == nullptr) {
        cout << ">> Belum ada resep." << endl;
    }
    adrResep R = LR.first;
    while (R != nullptr) {
        tampilDetailResep(R);
        R = R->next;
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
int hitungBahanResep(adrResep R) {
    int jumlah = 0;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

/* SYAHRAN FADHIL DAFANINDRA */
float hitungBiaya(adrResep R) {
    float total = 0;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        total = total + P->takaran * P->bahan->info.hargaPerSatuan;
        P = P->next;
    }
    // float di atas 8 juta sudah bulat, dan cast int bisa meluap
    if (total < 8000000) {
        total = (int)(total + 0.5f);
    }
    return total;
}

/* SYAHRAN FADHIL DAFANINDRA */
bool cekRelasi(adrResep R, adrBahan B) {
    adrRelasi P = R->firstRelasi;
    while (P != nullptr && P->bahan != B) {
        P = P->next;
    }
    return P != nullptr;
}

/* SYAHRAN FADHIL DAFANINDRA */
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

/* SYAHRAN FADHIL DAFANINDRA */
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

/* SYAHRAN FADHIL DAFANINDRA */
bool cekStokResep(adrResep R, int porsi) {
    bool cukup = true;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr && cukup) {
        float kebutuhan = P->takaran * porsi;
        if (P->bahan->info.stok + TOLERANSI_STOK < kebutuhan) {
            cukup = false;
        }
        P = P->next;
    }
    return cukup;
}

/* SYAHRAN FADHIL DAFANINDRA */
void kurangiStokResep(adrResep R, int porsi) {
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        float kebutuhan = P->takaran * porsi;
        P->bahan->info.stok = P->bahan->info.stok - kebutuhan;
        if (P->bahan->info.stok < TOLERANSI_STOK) {
            P->bahan->info.stok = 0;
        }
        P = P->next;
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
int porsiMaksimum(adrResep R) {
    int maksimum = 0;
    adrRelasi P = R->firstRelasi;
    while (P != nullptr) {
        int porsi = (int)((P->bahan->info.stok + TOLERANSI_STOK) / P->takaran);
        if (P == R->firstRelasi || porsi < maksimum) {
            maksimum = porsi;
        }
        P = P->next;
    }
    return maksimum;
}

/* SYAHRAN FADHIL DAFANINDRA */
void masakResep(adrResep R, int porsi) {
    if (porsi <= 0) {
        cout << ">> Jumlah porsi harus lebih dari 0." << endl;
    } else if (R->firstRelasi == nullptr) {
        cout << ">> Resep belum memiliki bahan." << endl;
    } else if (cekStokResep(R, porsi)) {
        kurangiStokResep(R, porsi);
        cout << ">> " << R->info.namaMasakan << " berhasil dimasak untuk " << porsi
             << " porsi." << endl << endl;
        const string GARIS = "+--------------------+--------------+--------------+--------------+";
        cout << GARIS << endl;
        tampilSel("Bahan", 18);
        tampilSel("Stok awal", 12);
        tampilSel("Dipakai", 12);
        tampilSel("Sisa stok", 12);
        cout << "|" << endl;
        cout << GARIS << endl;
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            float kebutuhan = P->takaran * porsi;
            string satuan = " " + P->bahan->info.satuan;
            tampilSel(P->bahan->info.namaBahan, 18);
            tampilSel(teksAngka(P->bahan->info.stok + kebutuhan) + satuan, 12);
            tampilSel(teksAngka(kebutuhan) + satuan, 12);
            tampilSel(teksAngka(P->bahan->info.stok) + satuan, 12);
            cout << "|" << endl;
            P = P->next;
        }
        cout << GARIS << endl;
    } else {
        cout << ">> Stok tidak cukup, jadi " << R->info.namaMasakan << " batal dimasak."
             << endl << endl;
        const string GARIS = "+--------------------+--------------+--------------+--------------+";
        cout << GARIS << endl;
        tampilSel("Bahan", 18);
        tampilSel("Dibutuhkan", 12);
        tampilSel("Stok", 12);
        tampilSel("Kurang", 12);
        cout << "|" << endl;
        cout << GARIS << endl;
        adrRelasi P = R->firstRelasi;
        while (P != nullptr) {
            float kebutuhan = P->takaran * porsi;
            if (P->bahan->info.stok + TOLERANSI_STOK < kebutuhan) {
                string satuan = " " + P->bahan->info.satuan;
                tampilSel(P->bahan->info.namaBahan, 18);
                tampilSel(teksAngka(kebutuhan) + satuan, 12);
                tampilSel(teksAngka(P->bahan->info.stok) + satuan, 12);
                tampilSel(teksAngka(kebutuhan - P->bahan->info.stok) + satuan, 12);
                cout << "|" << endl;
            }
            P = P->next;
        }
        cout << GARIS << endl;
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
void resepTidakDapatDimasak(ListResep LR) {
    const string GARIS = "+------+--------------------------+----------------------+";
    bool ada = false;
    adrResep R = LR.first;
    while (R != nullptr) {
        if (!cekStokResep(R, 1)) {
            if (!ada) {
                cout << GARIS << endl;
                tampilSel("Kode", 4);
                tampilSel("Nama masakan", 24);
                tampilSel("Bahan yang kurang", 20);
                cout << "|" << endl;
                cout << GARIS << endl;
            }
            bool pertama = true;
            adrRelasi P = R->firstRelasi;
            while (P != nullptr) {
                if (P->bahan->info.stok + TOLERANSI_STOK < P->takaran) {
                    tampilSel(pertama ? R->info.kodeResep : "", 4);
                    tampilSel(pertama ? R->info.namaMasakan : "", 24);
                    tampilSel(P->bahan->info.namaBahan, 20);
                    cout << "|" << endl;
                    pertama = false;
                }
                P = P->next;
            }
            cout << GARIS << endl;
            ada = true;
        }
        R = R->next;
    }
    if (!ada) {
        cout << ">> Semua resep dapat dimasak." << endl;
    }
}

/* ALFANDI HASSAN */
adrBahan searchBahan(ListBahan LB, string kodeBahan) {
    adrBahan P = LB.first;
    while (P != nullptr && P->info.kodeBahan != kodeBahan) {
        P = P->next;
    }
    return P;
}

/* ALFANDI HASSAN */
adrBahan bahanBerikutnya(ListBahan LB, string kodeSebelum) {
    adrBahan hasil = nullptr;
    adrBahan P = LB.first;
    while (P != nullptr) {
        if (P->info.kodeBahan > kodeSebelum &&
            (hasil == nullptr || P->info.kodeBahan < hasil->info.kodeBahan)) {
            hasil = P;
        }
        P = P->next;
    }
    return hasil;
}

/* ALFANDI HASSAN */
void insertFirstBahan(ListBahan &LB, adrBahan P) {
    P->next = LB.first;
    LB.first = P;
}

/* ALFANDI HASSAN */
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

/* ALFANDI HASSAN */
void tampilGarisBahan() {
    cout << "+------+-----------------+------------+-------------+--------------+------------------------------+" << endl;
}

/* ALFANDI HASSAN */
void tampilJudulBahan() {
    tampilGarisBahan();
    tampilSel("Kode", 4);
    tampilSel("Nama bahan", 15);
    tampilSel("Kategori", 10);
    tampilSel("Harga", 11);
    tampilSel("Stok", 12);
    tampilSel("Dipakai di resep", 28);
    cout << "|" << endl;
    tampilGarisBahan();
}

/* ALFANDI HASSAN */
void tampilBarisBahan(adrBahan B, ListResep LR) {
    tampilSel(B->info.kodeBahan, 4);
    tampilSel(B->info.namaBahan, 15);
    tampilSel(B->info.kategori, 10);
    tampilSel(teksRupiah(B->info.hargaPerSatuan), 11);
    tampilSel(teksAngka(B->info.stok) + " " + B->info.satuan, 12);
    bool dipakai = false;
    adrResep R = LR.first;
    while (R != nullptr) {
        if (cekRelasi(R, B)) {
            if (dipakai) {
                tampilSel("", 4);
                tampilSel("", 15);
                tampilSel("", 10);
                tampilSel("", 11);
                tampilSel("", 12);
            }
            tampilSel(R->info.kodeResep + " " + R->info.namaMasakan, 28);
            cout << "|" << endl;
            dipakai = true;
        }
        R = R->next;
    }
    if (!dipakai) {
        tampilSel("-", 28);
        cout << "|" << endl;
    }
    tampilGarisBahan();
}

/* ALFANDI HASSAN */
void tampilBahan(ListBahan LB, ListResep LR) {
    if (LB.first == nullptr) {
        cout << ">> Belum ada bahan." << endl;
    } else {
        tampilJudulBahan();
    }
    adrBahan P = bahanBerikutnya(LB, "");
    while (P != nullptr) {
        tampilBarisBahan(P, LR);
        P = bahanBerikutnya(LB, P->info.kodeBahan);
    }
}

/* ALFANDI HASSAN */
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

/* ALFANDI HASSAN */
void tampilPerubahanBiaya(ListResep LR, adrBahan B, int hargaBaru) {
    const string GARIS = "+------+--------------------------+----------------+----------------+";
    int hargaLama = B->info.hargaPerSatuan;
    bool ada = false;
    adrResep R = LR.first;
    while (R != nullptr) {
        if (cekRelasi(R, B)) {
            if (!ada) {
                cout << GARIS << endl;
                tampilSel("Kode", 4);
                tampilSel("Nama masakan", 24);
                tampilSel("Biaya lama", 14);
                tampilSel("Biaya baru", 14);
                cout << "|" << endl;
                cout << GARIS << endl;
                ada = true;
            }
            B->info.hargaPerSatuan = hargaBaru;
            float biayaBaru = hitungBiaya(R);
            B->info.hargaPerSatuan = hargaLama;
            tampilSel(R->info.kodeResep, 4);
            tampilSel(R->info.namaMasakan, 24);
            tampilSel(teksRupiah(R->info.estimasiBiaya), 14);
            tampilSel(teksRupiah(biayaBaru), 14);
            cout << "|" << endl;
        }
        R = R->next;
    }
    if (ada) {
        cout << GARIS << endl;
    } else {
        cout << ">> Bahan ini belum dipakai resep mana pun." << endl;
    }
}

/* ALFANDI HASSAN */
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

/* ALFANDI HASSAN */
void saranPengganti(ListBahan LB, adrBahan B) {
    if (B != nullptr && LB.first != nullptr) {
        adrBahan asal = LB.first;
        while (asal != nullptr && asal != B) {
            asal = asal->next;
        }
        if (asal != nullptr) {
            cout << ">> Saran pengganti untuk " << asal->info.namaBahan << ":" << endl;
            bool ada = false;
            if (asal->info.kategori != "") {
                adrBahan P = bahanBerikutnya(LB, "");
                while (P != nullptr) {
                    if (P != asal &&
                        P->info.kategori == asal->info.kategori &&
                        P->info.stok > 0) {
                        if (!ada) {
                            tampilJudulTabel("Kode", "Nama bahan", "Stok");
                        }
                        tampilBarisTabel(P->info.kodeBahan, P->info.namaBahan,
                                         teksAngka(P->info.stok) + " " + P->info.satuan);
                        ada = true;
                    }
                    P = bahanBerikutnya(LB, P->info.kodeBahan);
                }
            }
            if (ada) {
                tampilGarisTabel();
            } else {
                cout << ">> Tidak ada bahan pengganti." << endl;
            }
        }
    }
}

/* ALFANDI HASSAN */
void bahanTerbanyak(ListBahan LB, ListResep LR) {
    if (LB.first == nullptr) {
        cout << ">> Belum ada bahan." << endl;
    } else {
        int maksimum = 0;
        adrBahan B = bahanBerikutnya(LB, "");
        while (B != nullptr) {
            int jumlah = hitungResepBahan(LR, B);
            if (jumlah > maksimum) {
                maksimum = jumlah;
            }
            B = bahanBerikutnya(LB, B->info.kodeBahan);
        }

        if (maksimum == 0) {
            cout << ">> Belum ada bahan yang digunakan dalam resep." << endl;
        } else {
            cout << "Bahan yang paling banyak digunakan:" << endl;
            tampilJudulTabel("Kode", "Nama bahan", "Dipakai di");
            B = bahanBerikutnya(LB, "");
            while (B != nullptr) {
                int jumlah = hitungResepBahan(LR, B);
                if (jumlah == maksimum) {
                    tampilBarisTabel(B->info.kodeBahan, B->info.namaBahan,
                                     teksBulat(jumlah) + " resep");
                }
                B = bahanBerikutnya(LB, B->info.kodeBahan);
            }
            tampilGarisTabel();
        }
    }
}

/* ALFANDI HASSAN */
void insertLastPesanan(ListPesanan &LP, adrPesanan P) {
    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        adrPesanan Q = LP.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* ALFANDI HASSAN */
float hitungKebutuhanBahan(ListPesanan LP, adrBahan B) {
    float total = 0;
    adrPesanan P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->resep->firstRelasi;
        while (R != nullptr) {
            if (R->bahan == B) {
                total = total + R->takaran * P->porsi;
            }
            R = R->next;
        }
        P = P->next;
    }
    return total;
}

/* ALFANDI HASSAN */
void tampilPesanan(ListPesanan LP) {
    const string GARIS = "+----+--------------------------+---------+----------------+";
    cout << "Pesanan yang sudah masuk:" << endl;
    cout << GARIS << endl;
    tampilSel("No", 2);
    tampilSel("Menu", 24);
    tampilSel("Porsi", 7);
    tampilSel("Biaya bahan", 14);
    cout << "|" << endl;
    cout << GARIS << endl;
    int nomor = 1;
    double total = 0;
    adrPesanan P = LP.first;
    while (P != nullptr) {
        double biaya = (double)P->resep->info.estimasiBiaya * P->porsi;
        tampilSel(teksBulat(nomor), 2);
        tampilSel(P->resep->info.namaMasakan, 24);
        tampilSel(teksBulat(P->porsi), 7);
        tampilSel(teksRupiah(biaya), 14);
        cout << "|" << endl;
        total += biaya;
        nomor++;
        P = P->next;
    }
    cout << GARIS << endl;
    tampilSel("Total biaya bahan semua pesanan", 39);
    tampilSel(teksRupiah(total), 14);
    cout << "|" << endl;
    cout << GARIS << endl;
}

/* ALFANDI HASSAN */
void daftarBelanja(ListBahan LB, ListPesanan LP) {
    if (LP.first == nullptr) {
        cout << ">> Belum ada pesanan, jadi tambahkan pesanan terlebih dahulu." << endl;
    } else if (LB.first == nullptr) {
        cout << ">> Belum ada bahan." << endl;
    } else {
        tampilPesanan(LP);
        const string GARIS =
            "+-----------------+--------------+--------------+--------------+----------------+";
        cout << endl << "Bahan yang diperlukan:" << endl;
        cout << GARIS << endl;
        tampilSel("Bahan", 15);
        tampilSel("Dibutuhkan", 12);
        tampilSel("Stok gudang", 12);
        tampilSel("Harus dibeli", 12);
        tampilSel("Uang belanja", 14);
        cout << "|" << endl;
        cout << GARIS << endl;
        bool adaKekurangan = false;
        double totalBiaya = 0;
        adrBahan B = bahanBerikutnya(LB, "");
        while (B != nullptr) {
            float kebutuhan = hitungKebutuhanBahan(LP, B);
            if (kebutuhan > 0) {
                string satuan = " " + B->info.satuan;
                double kekurangan = kebutuhan - B->info.stok;
                tampilSel(B->info.namaBahan, 15);
                tampilSel(teksAngka(kebutuhan) + satuan, 12);
                tampilSel(teksAngka(B->info.stok) + satuan, 12);
                if (kekurangan > TOLERANSI_STOK) {
                    double biaya = kekurangan * B->info.hargaPerSatuan;
                    tampilSel(teksAngka(kekurangan) + satuan, 12);
                    tampilSel(teksRupiah(biaya + 0.5), 14);
                    totalBiaya += biaya;
                    adaKekurangan = true;
                } else {
                    tampilSel("cukup", 12);
                    tampilSel("-", 14);
                }
                cout << "|" << endl;
            }
            B = bahanBerikutnya(LB, B->info.kodeBahan);
        }
        cout << GARIS << endl;
        tampilSel("Total uang belanja", 60);
        tampilSel(teksRupiah(totalBiaya + 0.5), 14);
        cout << "|" << endl;
        cout << GARIS << endl;
        if (!adaKekurangan) {
            cout << ">> Semua bahan mencukupi, jadi tidak perlu belanja." << endl;
        }
    }
}

/* ALFANDI HASSAN */
void kosongkanPesanan(ListPesanan &LP) {
    while (LP.first != nullptr) {
        adrPesanan P = LP.first;
        LP.first = LP.first->next;
        delete P;
    }
}

/* REZA FAHRI AFIDAN */
void bangunPohonBiaya(ListResep LR, adrNode &root) {
    adrResep R = LR.first;
    while (R != nullptr) {
        R->info.estimasiBiaya = hitungBiaya(R);
        insertNode(root, alokasiNode(R));
        R = R->next;
    }
}

/* REZA FAHRI AFIDAN */
void perbaruiNodeResep(adrNode &root, adrResep R) {
    deleteNode(root, R->info.estimasiBiaya, R->info.kodeResep);
    R->info.estimasiBiaya = hitungBiaya(R);
    insertNode(root, alokasiNode(R));
}

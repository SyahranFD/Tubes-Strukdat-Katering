#include "menu.h"
#include "dataAwal.h"

using namespace std;

/* REZA FAHRI AFIDAN */
string rapikan(string s) {
    int awal = 0;
    int akhir = s.length();
    while (awal < akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) {
        awal++;
    }
    while (akhir > awal && (s[akhir - 1] == ' ' || s[akhir - 1] == '\t' || s[akhir - 1] == '\r')) {
        akhir--;
    }
    string hasil = "";
    for (int i = awal; i < akhir; i++) {
        hasil = hasil + s[i];
    }
    return hasil;
}

/* REZA FAHRI AFIDAN */
string hurufBesar(string s) {
    int n = s.length();
    for (int i = 0; i < n; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
    return s;
}

/* REZA FAHRI AFIDAN */
string hurufAwalBesar(string s) {
    int n = s.length();
    for (int i = 0; i < n; i++) {
        bool awalKata = i == 0 || s[i - 1] == ' ';
        if (awalKata && s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        } else if (!awalKata && s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] - 'A' + 'a';
        }
    }
    return s;
}

/* REZA FAHRI AFIDAN */
string bacaTeks(string label) {
    string teks;
    do {
        cout << label;
        getline(cin, teks);
        teks = rapikan(teks);
    } while (teks == "" && cin.good());
    return teks;
}

/* REZA FAHRI AFIDAN */
bool ubahAngka(string s, bool bulat, double &nilai) {
    int n = s.length();
    bool sah = n > 0 && n <= 12;
    bool koma = false;
    bool adaDigit = false;
    double pembagi = 1;
    int i = 0;
    nilai = 0;
    while (i < n && sah) {
        if (s[i] >= '0' && s[i] <= '9') {
            adaDigit = true;
            nilai = nilai * 10 + (s[i] - '0');
            if (koma) {
                pembagi = pembagi * 10;
            }
        } else if ((s[i] == '.' || s[i] == ',') && !koma && !bulat) {
            koma = true;
        } else {
            sah = false;
        }
        i++;
    }
    nilai = nilai / pembagi;
    return sah && adaDigit;
}

/* REZA FAHRI AFIDAN */
double bacaAngka(string label, double minimum, double maksimum, bool bulat) {
    double nilai = minimum;
    bool sah = false;
    while (!sah && cin.good()) {
        string teks = bacaTeks(label);
        sah = ubahAngka(teks, bulat, nilai) && nilai >= minimum && nilai <= maksimum;
        if (!sah && cin.good()) {
            cout << ">> Masukkan angka ";
            if (bulat) {
                cout << "bulat ";
            }
            cout << "dari " << minimum << " sampai " << teksRupiah(maksimum).substr(2)
                 << " tanpa titik ribuan." << endl;
        }
    }
    if (!sah) {
        nilai = minimum;
    }
    return nilai;
}

/* REZA FAHRI AFIDAN */
int bacaPilihan(int maksimum) {
    string teks;
    double nilai;
    int pilihan = -1;
    cout << "Pilih menu: ";
    if (!getline(cin, teks)) {
        pilihan = 0;
    } else if (ubahAngka(rapikan(teks), true, nilai) && nilai <= maksimum) {
        pilihan = (int)nilai;
    } else {
        cout << ">> Pilihan tidak ada, jadi masukkan angka 0 sampai " << maksimum << "." << endl;
    }
    cout << endl;
    return pilihan;
}

/* REZA FAHRI AFIDAN */
void tungguEnter() {
    if (cin.good()) {
        string teks;
        cout << endl << "Tekan Enter untuk lanjut...";
        getline(cin, teks);
    }
}

/* REZA FAHRI AFIDAN */
bool yakin(string tanya) {
    string jawab = hurufBesar(bacaTeks(tanya + " (y/t): "));
    cout << endl;
    return jawab == "Y" || jawab == "YA";
}

/* REZA FAHRI AFIDAN */
bool kodeSah(string kode, char awalan) {
    return kode.length() == 3 && kode[0] == awalan && kode[1] >= '0' && kode[1] <= '9' &&
           kode[2] >= '0' && kode[2] <= '9';
}

/* REZA FAHRI AFIDAN */
string susunKode(char awalan, int nomor) {
    string kode = "";
    kode = kode + awalan;
    kode = kode + (char)('0' + nomor / 10 % 10);
    kode = kode + (char)('0' + nomor % 10);
    return kode;
}

/* REZA FAHRI AFIDAN */
string bacaKodeResep(ListResep LR) {
    int nomor = 1;
    while (searchResep(LR, susunKode('R', nomor)) != nullptr) {
        nomor++;
    }
    string label = "Kode resep (contoh " + susunKode('R', nomor) + ", 0 = batal) : ";
    string kode = hurufBesar(bacaTeks(label));
    while (kode != "0" && cin.good() && (!kodeSah(kode, 'R') || searchResep(LR, kode) != nullptr)) {
        if (!kodeSah(kode, 'R')) {
            cout << ">> Kode resep berupa huruf R diikuti 2 angka." << endl;
        } else {
            cout << ">> Kode " << kode << " sudah dipakai " << searchResep(LR, kode)->info.namaMasakan << "." << endl;
        }
        kode = hurufBesar(bacaTeks(label));
    }
    return kode;
}

/* REZA FAHRI AFIDAN */
string bacaKodeBahan(ListBahan LB) {
    int nomor = 1;
    while (searchBahan(LB, susunKode('B', nomor)) != nullptr) {
        nomor++;
    }
    string label = "Kode bahan (contoh " + susunKode('B', nomor) + ", 0 = batal) : ";
    string kode = hurufBesar(bacaTeks(label));
    while (kode != "0" && cin.good() && (!kodeSah(kode, 'B') || searchBahan(LB, kode) != nullptr)) {
        if (!kodeSah(kode, 'B')) {
            cout << ">> Kode bahan berupa huruf B diikuti 2 angka." << endl;
        } else {
            cout << ">> Kode " << kode << " sudah dipakai " << searchBahan(LB, kode)->info.namaBahan << "." << endl;
        }
        kode = hurufBesar(bacaTeks(label));
    }
    return kode;
}

/* REZA FAHRI AFIDAN */
adrResep pilihResep(ListResep LR) {
    adrResep R = nullptr;
    if (LR.first == nullptr) {
        cout << ">> Belum ada resep." << endl;
    } else {
        cout << "Daftar resep:" << endl;
        tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
        adrResep P = LR.first;
        while (P != nullptr) {
            tampilBarisResep(P);
            P = P->next;
        }
        tampilGarisTabel();
        string kode = hurufBesar(bacaTeks("Kode resep (0 = batal): "));
        R = searchResep(LR, kode);
        while (R == nullptr && kode != "0" && cin.good()) {
            cout << ">> Kode " << kode << " tidak ada di daftar, coba lagi." << endl;
            kode = hurufBesar(bacaTeks("Kode resep (0 = batal): "));
            R = searchResep(LR, kode);
        }
        cout << endl;
        if (R == nullptr) {
            cout << ">> Dibatalkan." << endl;
        }
    }
    return R;
}

/* REZA FAHRI AFIDAN */
adrBahan pilihBahan(ListBahan LB) {
    adrBahan B = nullptr;
    if (LB.first == nullptr) {
        cout << ">> Belum ada bahan." << endl;
    } else {
        cout << "Daftar bahan:" << endl;
        tampilJudulTabel("Kode", "Nama bahan", "Stok");
        adrBahan P = bahanBerikutnya(LB, "");
        while (P != nullptr) {
            tampilBarisTabel(P->info.kodeBahan, P->info.namaBahan,
                             teksAngka(P->info.stok) + " " + P->info.satuan);
            P = bahanBerikutnya(LB, P->info.kodeBahan);
        }
        tampilGarisTabel();
        string kode = hurufBesar(bacaTeks("Kode bahan (0 = batal): "));
        B = searchBahan(LB, kode);
        while (B == nullptr && kode != "0" && cin.good()) {
            cout << ">> Kode " << kode << " tidak ada di daftar, coba lagi." << endl;
            kode = hurufBesar(bacaTeks("Kode bahan (0 = batal): "));
            B = searchBahan(LB, kode);
        }
        cout << endl;
        if (B == nullptr) {
            cout << ">> Dibatalkan." << endl;
        }
    }
    return B;
}

/* REZA FAHRI AFIDAN */
bool adaPesananResep(ListPesanan LP, adrResep R) {
    adrPesanan P = LP.first;
    while (P != nullptr && P->resep != R) {
        P = P->next;
    }
    return P != nullptr;
}

/* SYAHRAN FADHIL DAFANINDRA */
void tambahResep(ListResep &LR, adrNode &root) {
    string kode = bacaKodeResep(LR);
    if (kode == "0" || !cin.good()) {
        cout << endl << ">> Dibatalkan." << endl;
    } else {
        string nama = hurufAwalBesar(bacaTeks("Nama masakan : "));
        string kategori = hurufAwalBesar(bacaTeks("Kategori (contoh Paket Nasi) : "));
        cout << endl;
        adrResep R = tambahDataResep(LR, kode, nama, kategori);
        insertNode(root, alokasiNode(R));
        cout << ">> Resep " << kode << " ditambahkan, selanjutnya isi bahannya di menu kelola takaran." << endl << endl;
        tampilDetailResep(R);
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
void kelolaResep(ListResep &LR, ListPesanan LP, adrNode &root) {
    int pilihan;
    do {
        tampilJudul("KELOLA RESEP");
        cout << "1. Tambah resep" << endl;
        cout << "2. Hapus resep" << endl;
        cout << "3. Cari resep" << endl;
        cout << "4. Tampilkan semua resep" << endl;
        cout << "5. Hitung jumlah bahan resep" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaPilihan(5);

        if (pilihan == 1) {
            tambahResep(LR, root);
        } else if (pilihan == 2) {
            adrResep R = pilihResep(LR);
            if (R != nullptr && adaPesananResep(LP, R)) {
                cout << ">> Resep ini masih dipesan, jadi kosongkan dulu pesanan di menu daftar belanja." << endl;
            } else if (R != nullptr) {
                tampilDetailResep(R);
                if (yakin("Yakin hapus " + R->info.namaMasakan + "?")) {
                    string nama = R->info.namaMasakan;
                    deleteResep(LR, root, R);
                    cout << ">> " << nama << " sudah dihapus, bahannya tetap tersimpan." << endl;
                } else {
                    cout << ">> Penghapusan dibatalkan." << endl;
                }
            }
        } else if (pilihan == 3) {
            adrResep R = pilihResep(LR);
            if (R != nullptr) {
                tampilDetailResep(R);
            }
        } else if (pilihan == 4) {
            tampilResep(LR);
        } else if (pilihan == 5) {
            adrResep R = pilihResep(LR);
            if (R != nullptr) {
                tampilDetailResep(R);
                cout << ">> " << R->info.namaMasakan << " memakai " << hitungBahanResep(R) << " bahan." << endl;
            }
        }
        if (pilihan > 0) {
            tungguEnter();
        }
    } while (pilihan != 0);
}

/* ALFANDI HASSAN */
void tambahBahan(ListBahan &LB, ListResep LR) {
    string kode = bacaKodeBahan(LB);
    if (kode == "0" || !cin.good()) {
        cout << endl << ">> Dibatalkan." << endl;
    } else {
        string nama = hurufAwalBesar(bacaTeks("Nama bahan : "));
        string kategori = hurufAwalBesar(bacaTeks("Kategori (contoh Pokok, Protein, Bumbu, Cairan) : "));
        string satuan = bacaTeks("Satuan (contoh kg, butir, L) : ");
        int harga = (int)bacaAngka("Harga per " + satuan + " (Rp) : ", 0, 1000000, true);
        float stok = bacaAngka("Stok awal (" + satuan + ") : ", 0, 100000, false);
        cout << endl;
        tambahDataBahan(LB, kode, nama, kategori, satuan, harga, stok);
        cout << ">> Bahan " << kode << " ditambahkan." << endl << endl;
        tampilJudulBahan();
        tampilBarisBahan(searchBahan(LB, kode), LR);
    }
}

/* ALFANDI HASSAN */
void kelolaBahan(ListBahan &LB, ListResep LR, adrNode &root) {
    int pilihan;
    do {
        tampilJudul("KELOLA BAHAN");
        cout << "1. Tambah bahan" << endl;
        cout << "2. Hapus bahan" << endl;
        cout << "3. Cari bahan" << endl;
        cout << "4. Ubah harga bahan" << endl;
        cout << "5. Tampilkan semua bahan" << endl;
        cout << "6. Hitung jumlah resep pemakai" << endl;
        cout << "7. Saran bahan pengganti" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaPilihan(7);

        if (pilihan == 1) {
            tambahBahan(LB, LR);
        } else if (pilihan == 2) {
            adrBahan B = pilihBahan(LB);
            if (B != nullptr) {
                cout << "Resep yang terdampak jika " << B->info.namaBahan << " dihapus:" << endl;
                tampilPerubahanBiaya(LR, B, 0);
                if (yakin("Yakin hapus " + B->info.namaBahan + "?")) {
                    string nama = B->info.namaBahan;
                    int jumlah = hitungResepBahan(LR, B);
                    deleteBahan(LB, LR, root, B);
                    cout << ">> " << nama << " sudah dihapus beserta relasinya di " << jumlah << " resep." << endl;
                } else {
                    cout << ">> Penghapusan dibatalkan." << endl;
                }
            }
        } else if (pilihan == 3) {
            adrBahan B = pilihBahan(LB);
            if (B != nullptr) {
                tampilJudulBahan();
                tampilBarisBahan(B, LR);
            }
        } else if (pilihan == 4) {
            adrBahan B = pilihBahan(LB);
            if (B != nullptr) {
                int hargaLama = B->info.hargaPerSatuan;
                cout << "Harga " << B->info.namaBahan << " sekarang " << teksRupiah(hargaLama)
                     << " per " << B->info.satuan << "." << endl;
                int harga = (int)bacaAngka("Harga baru (0 = batal) : ", 0, 1000000, true);
                cout << endl;
                if (harga == 0) {
                    cout << ">> Dibatalkan." << endl;
                } else {
                    cout << ">> Harga " << B->info.namaBahan << " diubah dari " << teksRupiah(hargaLama)
                         << " menjadi " << teksRupiah(harga) << "." << endl << endl;
                    tampilPerubahanBiaya(LR, B, harga);
                    ubahHargaBahan(LR, root, B, harga);
                }
            }
        } else if (pilihan == 5) {
            tampilBahan(LB, LR);
        } else if (pilihan == 6) {
            adrBahan B = pilihBahan(LB);
            if (B != nullptr) {
                int jumlah = hitungResepBahan(LR, B);
                cout << ">> " << B->info.namaBahan << " dipakai " << jumlah << " resep." << endl;
                if (jumlah > 0) {
                    tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
                    adrResep R = LR.first;
                    while (R != nullptr) {
                        if (cekRelasi(R, B)) {
                            tampilBarisResep(R);
                        }
                        R = R->next;
                    }
                    tampilGarisTabel();
                }
            }
        } else if (pilihan == 7) {
            adrBahan B = pilihBahan(LB);
            if (B != nullptr) {
                saranPengganti(LB, B);
            }
        }
        if (pilihan > 0) {
            tungguEnter();
        }
    } while (pilihan != 0);
}

/* SYAHRAN FADHIL DAFANINDRA */
void isiBahanResep(ListBahan LB, adrResep R, adrNode &root) {
    string kode = "";
    while (kode != "0" && cin.good()) {
        tampilDetailResep(R);
        cout << "Bahan yang belum ada di resep ini:" << endl;
        tampilJudulTabel("Kode", "Nama bahan", "Stok");
        adrBahan P = bahanBerikutnya(LB, "");
        while (P != nullptr) {
            if (!cekRelasi(R, P)) {
                tampilBarisTabel(P->info.kodeBahan, P->info.namaBahan,
                                 teksAngka(P->info.stok) + " " + P->info.satuan);
            }
            P = bahanBerikutnya(LB, P->info.kodeBahan);
        }
        tampilGarisTabel();
        kode = hurufBesar(bacaTeks("Kode bahan (0 = selesai) : "));
        cout << endl;
        adrBahan B = searchBahan(LB, kode);
        if (kode == "0") {
            cout << ">> Selesai, " << R->info.namaMasakan << " memakai " << hitungBahanResep(R) << " bahan." << endl;
        } else if (B == nullptr) {
            cout << ">> Kode " << kode << " tidak ada di daftar, coba lagi." << endl << endl;
        } else if (cekRelasi(R, B)) {
            cout << ">> " << B->info.namaBahan << " sudah ada di resep ini." << endl << endl;
        } else {
            cout << "Takaran " << B->info.namaBahan << " untuk 1 porsi dalam " << B->info.satuan
                 << ", contoh 0.15" << endl;
            float takaran = bacaAngka("Takaran (0 = batal) : ", 0, 1000, false);
            cout << endl;
            if (takaran < 0.001) {
                cout << ">> " << B->info.namaBahan << " batal ditambahkan." << endl << endl;
            } else {
                float biayaLama = R->info.estimasiBiaya;
                insertLastRelasi(R, alokasiRelasi(B, takaran));
                perbaruiNodeResep(root, R);
                cout << ">> " << B->info.namaBahan << " ditambahkan, biaya per porsi berubah dari "
                     << teksRupiah(biayaLama) << " menjadi " << teksRupiah(R->info.estimasiBiaya)
                     << "." << endl << endl;
            }
        }
    }
}

/* SYAHRAN FADHIL DAFANINDRA */
void kelolaTakaran(ListBahan LB, ListResep LR, adrNode &root) {
    int pilihan;
    do {
        tampilJudul("KELOLA TAKARAN");
        cout << "1. Tambah bahan ke resep (relasi)" << endl;
        cout << "2. Hapus bahan dari resep (relasi)" << endl;
        cout << "3. Cek bahan pada resep (relasi)" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaPilihan(3);

        if (pilihan > 0) {
            adrResep R = pilihResep(LR);
            adrBahan B = nullptr;
            if (R != nullptr && pilihan == 1) {
                isiBahanResep(LB, R, root);
            } else if (R != nullptr) {
                tampilDetailResep(R);
                B = pilihBahan(LB);
            }
            if (B != nullptr) {
                bool berelasi = cekRelasi(R, B);
                float biayaLama = R->info.estimasiBiaya;
                if (pilihan == 2 && berelasi) {
                    if (yakin("Yakin hapus " + B->info.namaBahan + " dari " + R->info.namaMasakan + "?")) {
                        deleteRelasi(R, B);
                        perbaruiNodeResep(root, R);
                        cout << ">> " << B->info.namaBahan << " dihapus, biaya per porsi berubah dari "
                             << teksRupiah(biayaLama) << " menjadi " << teksRupiah(R->info.estimasiBiaya)
                             << "." << endl << endl;
                        tampilDetailResep(R);
                    } else {
                        cout << ">> Penghapusan dibatalkan." << endl;
                    }
                } else if (berelasi) {
                    cout << ">> Ya, " << R->info.namaMasakan << " memakai " << B->info.namaBahan << "." << endl;
                } else {
                    cout << ">> Tidak, " << R->info.namaMasakan << " tidak memakai " << B->info.namaBahan << "." << endl;
                }
            }
            tungguEnter();
        }
    } while (pilihan != 0);
}

/* REZA FAHRI AFIDAN */
void cariNodeBiaya(ListResep LR, adrNode root) {
    adrResep R = pilihResep(LR);
    adrNode P = nullptr;
    if (R != nullptr) {
        P = searchNode(root, R->info.estimasiBiaya, R->info.kodeResep);
    }
    if (R != nullptr && P == nullptr) {
        cout << ">> Node tidak ditemukan." << endl;
    } else if (P != nullptr) {
        const string GARIS =
            "+------------+------+--------------------------+----------------+";
        cout << GARIS << endl;
        tampilSel("Posisi", 10);
        tampilBarisTabel("Kode", "Nama masakan", "Biaya");
        cout << GARIS << endl;
        tampilSel("Node", 10);
        tampilNode(P);
        tampilSel("Anak kiri", 10);
        if (P->left == nullptr) {
            tampilBarisTabel("-", "tidak ada", "-");
        } else {
            tampilNode(P->left);
        }
        tampilSel("Anak kanan", 10);
        if (P->right == nullptr) {
            tampilBarisTabel("-", "tidak ada", "-");
        } else {
            tampilNode(P->right);
        }
        cout << GARIS << endl;
    }
}

/* REZA FAHRI AFIDAN */
void menuPohonBiaya(ListResep LR, adrNode root) {
    int pilihan;
    do {
        tampilJudul("POHON BIAYA RESEP");
        cout << "1. Cari node" << endl;
        cout << "2. Traversal in-order" << endl;
        cout << "3. Traversal pre-order" << endl;
        cout << "4. Traversal post-order" << endl;
        cout << "5. Biaya minimum dan maksimum" << endl;
        cout << "6. Tinggi pohon dan jumlah node" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaPilihan(6);

        if (pilihan > 0 && root == nullptr) {
            cout << ">> Pohon biaya masih kosong." << endl;
        } else if (pilihan == 1) {
            cariNodeBiaya(LR, root);
        } else if (pilihan == 2) {
            cout << "Traversal in-order (biaya termurah ke termahal):" << endl;
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            inOrder(root);
            tampilGarisTabel();
        } else if (pilihan == 3) {
            cout << "Traversal pre-order (root, kiri, kanan):" << endl;
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            preOrder(root);
            tampilGarisTabel();
        } else if (pilihan == 4) {
            cout << "Traversal post-order (kiri, kanan, root):" << endl;
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            postOrder(root);
            tampilGarisTabel();
        } else if (pilihan == 5) {
            adrNode kecil = nilaiMin(root);
            adrNode besar = nilaiMax(root);
            cout << "Biaya minimum:" << endl;
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            cariRentangBiaya(root, kecil->key, kecil->key);
            tampilGarisTabel();
            cout << "Biaya maksimum:" << endl;
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            cariRentangBiaya(root, besar->key, besar->key);
            tampilGarisTabel();
        } else if (pilihan == 6) {
            cout << ">> Tinggi pohon : " << tinggiTree(root) << endl;
            cout << ">> Jumlah node  : " << jumlahNode(root) << endl;
        }
        if (pilihan > 0) {
            tungguEnter();
        }
    } while (pilihan != 0);
}

/* SYAHRAN FADHIL DAFANINDRA */
void menuMasak(ListResep LR) {
    tampilJudul("MASAK RESEP");
    adrResep R = pilihResep(LR);
    if (R != nullptr && R->firstRelasi == nullptr) {
        cout << ">> Resep ini belum memiliki bahan, jadi isi dulu di menu kelola takaran." << endl;
    } else if (R != nullptr) {
        tampilDetailResep(R);
        cout << "Stok sekarang cukup untuk " << porsiMaksimum(R) << " porsi." << endl;
        int porsi = (int)bacaAngka("Jumlah porsi (0 = batal) : ", 0, 2000, true);
        cout << endl;
        if (porsi == 0) {
            cout << ">> Dibatalkan." << endl;
        } else {
            masakResep(R, porsi);
        }
    }
    tungguEnter();
}

/* REZA FAHRI AFIDAN */
void menuCariAnggaran(ListResep LR, adrNode root) {
    tampilJudul("CARI RESEP SESUAI ANGGARAN");
    if (root != nullptr) {
        cout << "Biaya resep saat ini " << teksRupiah(nilaiMin(root)->key) << " sampai "
             << teksRupiah(nilaiMax(root)->key) << " per porsi." << endl;
    }
    float bawah = bacaAngka("Anggaran minimum: Rp", 0, 2000000000, true);
    float atas = bacaAngka("Anggaran maksimum: Rp", 0, 2000000000, true);
    cout << endl;
    if (bawah > atas) {
        cout << ">> Anggaran minimum tidak boleh lebih besar dari maksimum." << endl;
    } else {
        bool ada = false;
        adrResep R = LR.first;
        while (R != nullptr && !ada) {
            ada = R->info.estimasiBiaya >= bawah && R->info.estimasiBiaya <= atas;
            R = R->next;
        }
        if (ada) {
            tampilJudulTabel("Kode", "Nama masakan", "Biaya/porsi");
            cariRentangBiaya(root, bawah, atas);
            tampilGarisTabel();
        } else {
            cout << ">> Tidak ada resep dalam rentang anggaran itu." << endl;
        }
    }
    tungguEnter();
}

/* SYAHRAN FADHIL DAFANINDRA */
void menuLaporan(ListBahan LB, ListResep LR) {
    tampilJudul("LAPORAN STOK DAN PEMAKAIAN");
    bahanTerbanyak(LB, LR);
    cout << endl;
    cout << "Resep yang tidak dapat dimasak:" << endl;
    resepTidakDapatDimasak(LR);
    tungguEnter();
}

/* ALFANDI HASSAN */
void menuBelanja(ListBahan LB, ListResep LR, ListPesanan &LP) {
    int pilihan;
    do {
        tampilJudul("DAFTAR BELANJA");
        cout << "Catat pesanan dulu, lalu lihat bahan yang harus dibeli." << endl << endl;
        cout << "1. Tambah pesanan" << endl;
        cout << "2. Lihat daftar belanja" << endl;
        cout << "3. Kosongkan pesanan" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaPilihan(3);

        if (pilihan == 1) {
            adrResep R = pilihResep(LR);
            if (R != nullptr && R->firstRelasi == nullptr) {
                cout << ">> Resep ini belum memiliki bahan, jadi isi dulu di menu kelola takaran." << endl;
            } else if (R != nullptr) {
                cout << "Pesanan " << R->info.namaMasakan << ", " << teksRupiah(R->info.estimasiBiaya)
                     << " per porsi." << endl;
                int porsi = (int)bacaAngka("Jumlah porsi (0 = batal) : ", 0, 2000, true);
                cout << endl;
                if (porsi == 0) {
                    cout << ">> Dibatalkan." << endl;
                } else {
                    insertLastPesanan(LP, alokasiPesanan(R, porsi));
                    cout << ">> " << R->info.namaMasakan << " sebanyak " << porsi << " porsi masuk ke pesanan." << endl << endl;
                    tampilPesanan(LP);
                }
            }
        } else if (pilihan == 2) {
            daftarBelanja(LB, LP);
        } else if (pilihan == 3 && LP.first == nullptr) {
            cout << ">> Belum ada pesanan." << endl;
        } else if (pilihan == 3) {
            tampilPesanan(LP);
            if (yakin("Yakin hapus semua pesanan?")) {
                kosongkanPesanan(LP);
                cout << ">> Semua pesanan sudah dihapus." << endl;
            } else {
                cout << ">> Penghapusan dibatalkan." << endl;
            }
        }
        if (pilihan > 0) {
            tungguEnter();
        }
    } while (pilihan != 0);
}

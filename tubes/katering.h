#ifndef KATERING_H_INCLUDED
#define KATERING_H_INCLUDED

#include <iostream>
#include <string>
#include "tree.h"

using namespace std;

struct infoBahan {
    string kodeBahan;
    string namaBahan;
    string kategori;
    string satuan;
    int hargaPerSatuan;
    float stok;
};

struct infoResep {
    string kodeResep;
    string namaMasakan;
    string kategori;
    float estimasiBiaya;
};

typedef struct elmBahan *adrBahan;
typedef struct elmRelasi *adrRelasi;
typedef struct elmPesanan *adrPesanan;

struct elmBahan {
    infoBahan info;
    adrBahan next;
};

struct elmRelasi {
    float takaran;
    adrBahan bahan;
    adrRelasi next;
};

struct elmResep {
    infoResep info;
    adrRelasi firstRelasi;
    adrResep next;
};

struct ListBahan {
    adrBahan first;
};

struct ListResep {
    adrResep first;
};

struct elmPesanan {
    adrResep resep;
    int porsi;
    adrPesanan next;
};

struct ListPesanan {
    adrPesanan first;
};

void createListBahan(ListBahan &LB);
/* I.S. sembarang
   F.S. terbentuk list bahan kosong */

void createListResep(ListResep &LR);
/* I.S. sembarang
   F.S. terbentuk list resep kosong */

void createListPesanan(ListPesanan &LP);
/* I.S. sembarang
   F.S. terbentuk list pesanan kosong */

adrBahan alokasiBahan(infoBahan X);
/* I.S. X terdefinisi
   F.S. mengembalikan elemen bahan baru berisi X, next bernilai nullptr */

adrResep alokasiResep(infoResep X);
/* I.S. X terdefinisi
   F.S. mengembalikan elemen resep baru berisi X, tanpa relasi dan next bernilai nullptr */

adrRelasi alokasiRelasi(adrBahan B, float takaran);
/* I.S. B terdefinisi, takaran lebih dari 0
   F.S. mengembalikan elemen relasi baru yang menunjuk B, next bernilai nullptr */

adrPesanan alokasiPesanan(adrResep R, int porsi);
/* I.S. R terdefinisi, porsi lebih dari 0
   F.S. mengembalikan elemen pesanan baru yang menunjuk R, next bernilai nullptr */

adrResep searchResep(ListResep LR, string kodeResep);
/* I.S. list resep mungkin kosong
   F.S. mengembalikan alamat resep berkode kodeResep, atau nullptr jika tidak ada */

void insertLastResep(ListResep &LR, adrResep R);
/* I.S. list resep mungkin kosong, R terdefinisi dan kodenya belum dipakai
   F.S. menempatkan elemen beralamat R pada akhir list resep */

void deleteResep(ListResep &LR, adrNode &root, adrResep R);
/* I.S. R ada di list resep dan tidak sedang dipesan
   F.S. node R di tree, semua relasi R, dan elemen R dihapus, bahan tetap ada */

void tampilDetailResep(adrResep R);
/* I.S. R terdefinisi
   F.S. menampilkan data resep R beserta tabel bahan dan takarannya */

void tampilResep(ListResep LR);
/* I.S. list resep mungkin kosong
   F.S. menampilkan semua resep beserta bahan dan takarannya */

int hitungBahanResep(adrResep R);
/* I.S. R terdefinisi
   F.S. mengembalikan jumlah bahan pada resep R */

float hitungBiaya(adrResep R);
/* I.S. R terdefinisi
   F.S. mengembalikan biaya bahan resep R untuk 1 porsi, dibulatkan ke rupiah */

string teksBulat(double nilai);
/* I.S. nilai tidak negatif
   F.S. mengembalikan bagian bulat nilai sebagai teks */

string teksAngka(double nilai);
/* I.S. nilai tidak negatif
   F.S. mengembalikan nilai sebagai teks dengan paling banyak 3 angka desimal */

string teksRupiah(double nilai);
/* I.S. nilai tidak negatif
   F.S. mengembalikan nilai sebagai teks rupiah dengan titik pemisah ribuan */

void tampilKolom(string teks, int lebar);
/* I.S. sembarang
   F.S. menampilkan teks lalu spasi sampai selebar kolom */

void tampilSel(string teks, int lebar);
/* I.S. sembarang
   F.S. menampilkan satu sel tabel berisi teks */

void tampilJudul(string judul);
/* I.S. sembarang
   F.S. menampilkan judul menu di antara dua garis */

void tampilGarisTabel();
/* I.S. sembarang
   F.S. menampilkan garis tabel tiga kolom */

void tampilBarisTabel(string kolom1, string kolom2, string kolom3);
/* I.S. sembarang
   F.S. menampilkan satu baris tabel tiga kolom */

void tampilJudulTabel(string kolom1, string kolom2, string kolom3);
/* I.S. sembarang
   F.S. menampilkan kepala tabel tiga kolom */

void tampilBarisResep(adrResep R);
/* I.S. R terdefinisi
   F.S. menampilkan kode, nama, dan biaya resep R sebagai satu baris tabel */

adrBahan searchBahan(ListBahan LB, string kodeBahan);
/* I.S. list bahan mungkin kosong
   F.S. mengembalikan alamat bahan berkode kodeBahan, atau nullptr jika tidak ada */

adrBahan bahanBerikutnya(ListBahan LB, string kodeSebelum);
/* I.S. list bahan mungkin kosong
   F.S. mengembalikan bahan berkode terkecil setelah kodeSebelum, atau nullptr jika tidak ada */

void insertFirstBahan(ListBahan &LB, adrBahan P);
/* I.S. list bahan mungkin kosong, P terdefinisi dan kodenya belum dipakai
   F.S. menempatkan elemen beralamat P pada awal list bahan */

void deleteBahan(ListBahan &LB, ListResep LR, adrNode &root, adrBahan B);
/* I.S. B ada di list bahan
   F.S. semua relasi ke B dan elemen B dihapus, biaya resep dan tree diperbarui */

void tampilGarisBahan();
/* I.S. sembarang
   F.S. menampilkan garis tabel bahan */

void tampilJudulBahan();
/* I.S. sembarang
   F.S. menampilkan kepala tabel bahan */

void tampilBarisBahan(adrBahan B, ListResep LR);
/* I.S. B terdefinisi, list resep mungkin kosong
   F.S. menampilkan data bahan B beserta resep yang memakainya */

void tampilBahan(ListBahan LB, ListResep LR);
/* I.S. list bahan mungkin kosong
   F.S. menampilkan semua bahan beserta resep yang memakainya */

int hitungResepBahan(ListResep LR, adrBahan B);
/* I.S. list resep mungkin kosong, B terdefinisi
   F.S. mengembalikan jumlah resep yang memakai B */

void tampilPerubahanBiaya(ListResep LR, adrBahan B, int hargaBaru);
/* I.S. B terdefinisi, hargaBaru tidak negatif
   F.S. menampilkan biaya lama dan baru resep yang memakai B, data tidak berubah */

void ubahHargaBahan(ListResep LR, adrNode &root, adrBahan B, int hargaBaru);
/* I.S. B ada di list bahan, hargaBaru tidak negatif
   F.S. harga B berubah, biaya resep yang memakai B dan tree diperbarui */

void saranPengganti(ListBahan LB, adrBahan B);
/* I.S. B ada di list bahan
   F.S. menampilkan bahan lain yang sekategori dengan B dan stoknya masih ada */

bool cekRelasi(adrResep R, adrBahan B);
/* I.S. R dan B terdefinisi
   F.S. mengembalikan true jika resep R memakai bahan B */

void insertLastRelasi(adrResep R, adrRelasi P);
/* I.S. P terdefinisi dan bahannya belum dipakai R
   F.S. menempatkan elemen beralamat P pada akhir list relasi milik R */

void deleteRelasi(adrResep R, adrBahan B);
/* I.S. list relasi milik R mungkin kosong
   F.S. relasi R ke B dihapus jika ada, R dan B tetap ada */

bool cekStokResep(adrResep R, int porsi);
/* I.S. R terdefinisi, porsi lebih dari 0
   F.S. mengembalikan true jika stok semua bahan cukup, stok tidak berubah */

void kurangiStokResep(adrResep R, int porsi);
/* I.S. stok semua bahan R cukup untuk porsi tersebut
   F.S. stok setiap bahan berkurang sesuai porsi */

int porsiMaksimum(adrResep R);
/* I.S. R terdefinisi
   F.S. mengembalikan porsi terbanyak yang bisa dimasak dengan stok sekarang */

void masakResep(adrResep R, int porsi);
/* I.S. R terdefinisi
   F.S. stok berkurang jika semua bahan cukup, jika tidak stok tetap */

void bahanTerbanyak(ListBahan LB, ListResep LR);
/* I.S. list bahan dan list resep mungkin kosong
   F.S. menampilkan bahan yang dipakai resep terbanyak */

void resepTidakDapatDimasak(ListResep LR);
/* I.S. list resep mungkin kosong
   F.S. menampilkan resep yang stoknya tidak cukup untuk 1 porsi beserta bahan yang kurang */

void insertLastPesanan(ListPesanan &LP, adrPesanan P);
/* I.S. list pesanan mungkin kosong, P terdefinisi
   F.S. menempatkan elemen beralamat P pada akhir list pesanan */

float hitungKebutuhanBahan(ListPesanan LP, adrBahan B);
/* I.S. list pesanan mungkin kosong, B terdefinisi
   F.S. mengembalikan jumlah bahan B yang diperlukan semua pesanan */

void tampilPesanan(ListPesanan LP);
/* I.S. list pesanan tidak kosong
   F.S. menampilkan semua pesanan beserta porsi dan biaya bahannya */

void daftarBelanja(ListBahan LB, ListPesanan LP);
/* I.S. list bahan dan list pesanan mungkin kosong
   F.S. menampilkan pesanan, kebutuhan bahan, dan yang harus dibeli, stok tetap */

void kosongkanPesanan(ListPesanan &LP);
/* I.S. list pesanan mungkin kosong
   F.S. semua elemen pesanan dihapus, list pesanan kosong */

void bangunPohonBiaya(ListResep LR, adrNode &root);
/* I.S. tree kosong, list resep mungkin kosong
   F.S. estimasi biaya setiap resep terisi dan setiap resep punya satu node */

void perbaruiNodeResep(adrNode &root, adrResep R);
/* I.S. node R di tree masih memakai biaya lama
   F.S. estimasi biaya R dihitung ulang dan node R dipindah sesuai biaya baru */

#endif

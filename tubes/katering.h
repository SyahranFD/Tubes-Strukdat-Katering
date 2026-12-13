#ifndef KATERING_H_INCLUDED
#define KATERING_H_INCLUDED

#include <cstddef>
#include <string>

#define Nil NULL

/* Data bahan dan resep */
struct infoBahan {
    std::string kodeBahan;
    std::string namaBahan;
    std::string kategoriBahan;
    std::string satuan;
    int hargaPerSatuan;
    float stok;
};

struct infoResep {
    std::string kodeResep;
    std::string namaMasakan;
    std::string kategori;
    int jumlahPorsi;
    float estimasiBiaya;
};

/* Alamat elemen */
typedef struct elmBahan *adrBahan;
typedef struct elmResep *adrResep;
typedef struct elmRelasi *adrRelasi;
typedef struct elmPesanan *adrPesanan;
typedef struct nodeBST *adrNode;

/* MLL resep dan bahan */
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
    adrResep last;
};

/* Pesanan menyimpan alamat resep yang ada di ListResep. */
struct elmPesanan {
    adrResep resep;
    int porsi;
    adrPesanan next;
};

struct ListPesanan {
    adrPesanan first;
};

/* Indeks biaya */
struct nodeBST {
    float key;
    adrResep resep;
    adrNode left;
    adrNode right;
};

/* Pembuatan list kosong */
void createListBahan(ListBahan &LB);
void createListResep(ListResep &LR);
void createListPesanan(ListPesanan &LP);
/* I.S. List belum diinisialisasi.
   F.S. first dan last (jika ada) bernilai Nil. */

/* Alokasi menghasilkan elemen baru dengan tautan list bernilai Nil. */
adrBahan alokasiBahan(infoBahan X);
adrResep alokasiResep(infoResep X);
adrRelasi alokasiRelasi(adrBahan B, float takaran);
adrPesanan alokasiPesanan(adrResep R, int porsi);

/* Resep */
adrResep searchResep(ListResep LR, std::string kodeResep);
/* Mengembalikan alamat resep dengan kode tersebut, atau Nil jika tidak ada. */

void insertLastResep(ListResep &LR, adrResep R);
/* I.S. R sudah dialokasikan, kodenya unik dan jumlah porsinya positif.
   F.S. R menjadi elemen terakhir LR. Pemanggil mengurus indeks biaya. */

void deleteResep(ListResep &LR, adrNode &root, adrResep R);
/* I.S. R ada di LR dan tidak sedang ditunjuk pesanan.
   F.S. Node indeks, relasi dan R dilepas. Seluruh bahan tetap ada. */

void tampilResep(ListResep LR);
int hitungBahanResep(adrResep R);
float hitungBiaya(adrResep R);
/* Mengembalikan biaya untuk jumlah porsi dasar tanpa mengubah key lama. */

/* Bahan */
adrBahan searchBahan(ListBahan LB, std::string kodeBahan);
/* Mengembalikan alamat bahan dengan kode tersebut, atau Nil jika tidak ada. */

void insertFirstBahan(ListBahan &LB, adrBahan P);
/* I.S. LB mungkin kosong. P sudah dialokasikan dan kodenya belum ada di LB.
   F.S. LB.first menunjuk P. P->next menunjuk kepala lama LB. */

void deleteBahan(ListBahan &LB, ListResep LR, adrNode &root, adrBahan B);
/* I.S. B ada di LB.
   F.S. Semua relasi ke B dan simpul B dilepas. Biaya dan BST sudah sesuai. */

void tampilBahan(ListBahan LB, ListResep LR);
int hitungResepBahan(ListResep LR, adrBahan B);

void ubahHargaBahan(ListResep LR, adrNode &root, adrBahan B, int hargaBaru);
/* I.S. B terdaftar, hargaBaru tidak negatif dan indeks sesuai dengan LR.
   F.S. Harga B, biaya resep pemakai dan key di BST sudah diperbarui. */

void saranPengganti(ListBahan LB, adrBahan B);
/* I.S. B ada di LB.
   F.S. Tampil bahan lain dengan kategoriBahan yang sama dan stok positif.
        Satuan boleh berbeda. Komposisi resep tetap. */

/* Relasi takaran */
bool cekRelasi(adrResep R, adrBahan B);

void insertLastRelasi(adrResep R, adrRelasi P);
/* I.S. P menunjuk bahan yang belum dipakai R. Takarannya positif.
   F.S. P menjadi relasi terakhir R. Pemanggil menyinkronkan indeks. */

void deleteRelasi(adrResep R, adrBahan B);
/* I.S. R memakai B.
   F.S. Relasi dilepas. R dan B tetap hidup. Pemanggil menyinkronkan indeks. */

/* Stok dan pemakaian */
bool cekStokResep(adrResep R, int porsi);
/* Memeriksa kecukupan semua bahan tanpa mengurangi stok. */

void kurangiStokResep(adrResep R, int porsi);
/* I.S. Seluruh bahan sudah diperiksa dan cukup untuk porsi yang diminta.
   F.S. Stok tiap bahan berkurang sesuai kebutuhan. */

void masakResep(adrResep R, int porsi);
/* I.S. R memiliki komposisi dan porsi yang diminta positif.
   F.S. Jika satu bahan kurang, stok seluruh bahan tetap.
        Jika semua cukup, stok berkurang sesuai porsi. */

void bahanTerbanyak(ListBahan LB, ListResep LR);
/* Tampilkan bahan dengan jumlah resep pemakai terbanyak. */

void resepTidakDapatDimasak(ListResep LR);
/* Periksa stok untuk jumlah porsi dasar masing-masing resep. */

/* Daftar belanja */
void insertLastPesanan(ListPesanan &LP, adrPesanan P);
/* I.S. P menunjuk resep yang masih ada dan jumlah porsinya positif.
   F.S. P menjadi pesanan terakhir di LP. */

float hitungKebutuhanBahan(ListPesanan LP, adrBahan B);
/* Mengembalikan total kebutuhan B dari semua pesanan sebelum dikurangi stok. */

void daftarBelanja(ListBahan LB, ListPesanan LP);
/* Tampilkan kekurangan tiap bahan beserta biaya pembelian tanpa mengubah stok. */

void kosongkanPesanan(ListPesanan &LP);
/* I.S. LP mungkin kosong.
   F.S. Semua elemen pesanan dilepas. LP.first bernilai Nil dan resep tetap ada. */

/* Pohon biaya resep */
void createTree(adrNode &root);
adrNode alokasiNode(adrResep R);
/* Key diambil dari estimasiBiaya milik R. Kedua anak bernilai Nil. */

void insertNode(adrNode &root, adrNode P);
/* I.S. Resep yang ditunjuk P belum terindeks.
   F.S. Key lebih kecil masuk ke kiri, key sama atau lebih besar ke kanan. */

adrNode searchNode(adrNode root, float key, std::string kodeResep);
/* Mengembalikan node yang cocok pada kedua nilai, atau Nil. */

void deleteNode(adrNode &root, float key, std::string kodeResep);
/* I.S. Pohon mungkin kosong.
   F.S. Node yang cocok dilepas bila ada. Resep asal tetap hidup.
        Untuk dua anak, gunakan penerus in-order dari subtree kanan. */

void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);

adrNode nilaiMin(adrNode root);
adrNode nilaiMax(adrNode root);
/* Keduanya mengembalikan Nil jika pohon kosong. */

int tinggiTree(adrNode root);
/* Tinggi dihitung dalam jumlah simpul. Pohon kosong 0 dan daun 1. */

int jumlahNode(adrNode root);

void bangunPohonBiaya(ListResep LR, adrNode &root);
/* I.S. Data awal dan relasi sudah dimuat. root bernilai Nil.
   F.S. Biaya setiap resep tersimpan dan tiap resep memiliki satu node. */

void perbaruiNodeResep(adrNode &root, adrResep R);
/* I.S. Estimasi biaya R masih menyimpan key lama.
   F.S. Node lama dilepas, biaya dihitung ulang dan R diindeks kembali. */

void cariRentangBiaya(adrNode root, float bawah, float atas);
/* Tampilkan hasil secara in-order, termasuk kedua batas dan biaya kembar. */

#endif // KATERING_H_INCLUDED
